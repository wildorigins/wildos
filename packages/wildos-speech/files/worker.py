"""Kokoro in a process of its own, started by sd_wildos when there is
something to say. It exits after a couple of minutes with nothing to do, so
the model's ~300 MB is only held while speech is in use.

Requests arrive as JSON lines on stdin:
  {"id": 1, "text": "...", "voice": "bf_emma", "lang": "en-gb", "speed": 1.0, "volume": 1.0}
  {"cancel": 1}
Audio goes out on stdout as frames: request id and byte count (two
little-endian uint32), then 16-bit 24 kHz mono samples. A count of 0 ends
the request; 0xFFFFFFFF says it failed.
"""

import json
import os
import queue
import struct
import sys
import threading

# Run with python -I, which leaves the script's own folder off the path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import layout  # noqa: E402

IDLE_EXIT = 120
END = 0
FAILED = 0xFFFFFFFF
SENTENCE_GAP = 0.25

sys.path.insert(0, layout.ORT_DIR)

import numpy as np  # noqa: E402

from kokoro import SAMPLE_RATE, Kokoro  # noqa: E402

out = sys.stdout.buffer
requests = queue.Queue()
cancelled = set()
lock = threading.Lock()


def reader():
    for line in sys.stdin:
        try:
            msg = json.loads(line)
        except ValueError:
            continue
        if 'cancel' in msg:
            with lock:
                cancelled.add(msg['cancel'])
        else:
            requests.put(msg)
    requests.put(None)


def send(rid, data=b'', count=None):
    out.write(struct.pack('<II', rid, len(data) if count is None else count))
    out.write(data)
    out.flush()


def main():
    threading.Thread(target=reader, daemon=True).start()
    engine = Kokoro(layout.MODEL, layout.VOICES, layout.VOCAB)
    gap = np.zeros(int(SENTENCE_GAP * SAMPLE_RATE), dtype=np.int16).tobytes()
    while True:
        try:
            msg = requests.get(timeout=IDLE_EXIT)
        except queue.Empty:
            return
        if msg is None:
            return
        rid = msg['id']
        try:
            first = True
            for audio in engine.speak(msg['text'], msg['voice'], msg['lang'], msg.get('speed', 1.0)):
                with lock:
                    if rid in cancelled:
                        break
                pcm = (np.clip(audio * msg.get('volume', 1.0), -1, 1) * 32767).astype('<i2').tobytes()
                if not first:
                    send(rid, gap)
                send(rid, pcm)
                first = False
            send(rid)
        except Exception as error:  # a bad request must not take the worker down
            print(f'wildos-speech: {error}', file=sys.stderr)
            send(rid, count=FAILED)
        with lock:
            cancelled.discard(rid)


if __name__ == '__main__':
    try:
        main()
    except (BrokenPipeError, KeyboardInterrupt):
        os._exit(0)
