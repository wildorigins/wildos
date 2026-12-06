"""Kokoro text to speech on the PC: eSpeak NG turns words into phonemes the
same way kokoro-onnx does (checked against it), and Kokoro's model turns
them into 24 kHz audio."""

import ctypes
import json
import re
import threading
import zipfile

import numpy as np

SAMPLE_RATE = 24000
MAX_TOKENS = 510

# Marks Kokoro was trained to pause on; text between them is phonemized
# separately because eSpeak drops punctuation from its phoneme output.
_MARKS = re.compile(r'((?:\s*(?:[;:,.!?¡¿—…"«»“”()]+(?=\s|$)|(?<=\s)[;:,.!?¡¿—…"«»“”()]+|^[;:,.!?¡¿—…"«»“”()]+)\s*)+)')
_SENTENCE_END = re.compile(r'(?<=[.!?…])\s+')
_LANG_FLAG = re.compile(r'\([a-z\-]+\)')


class _VoiceSpec(ctypes.Structure):
    _fields_ = [('name', ctypes.c_char_p), ('languages', ctypes.c_char_p),
                ('identifier', ctypes.c_char_p), ('gender', ctypes.c_ubyte),
                ('age', ctypes.c_ubyte), ('variant', ctypes.c_ubyte),
                ('xx1', ctypes.c_ubyte)]


class Phonemizer:
    _lock = threading.Lock()

    def __init__(self):
        self._lib = ctypes.CDLL('libespeak-ng.so.1')
        # 0x02: AUDIO_OUTPUT_SYNCHRONOUS, nothing is played
        if self._lib.espeak_Initialize(0x02, 0, None, 0) <= 0:
            raise RuntimeError('eSpeak NG would not start')
        f = self._lib.espeak_TextToPhonemes
        f.restype = ctypes.c_char_p
        f.argtypes = [ctypes.POINTER(ctypes.c_char_p), ctypes.c_int, ctypes.c_int]
        self._voice = None

    def _chunk(self, text, voice):
        if voice != self._voice:
            spec = _VoiceSpec(None, voice.encode(), None, 0, 0, 0, 0)
            if self._lib.espeak_SetVoiceByProperties(ctypes.byref(spec)) != 0:
                raise ValueError(f'eSpeak NG has no voice for {voice}')
            self._voice = voice
        ptr = ctypes.pointer(ctypes.c_char_p(text.encode()))
        out = []
        # IPA, phonemes separated by "_", which the vocabulary then drops
        while ptr.contents.value is not None:
            ph = self._lib.espeak_TextToPhonemes(ptr, 1, ord('_') << 8 | 0x02)
            if ph:
                out.append(ph.decode())
        line = ' '.join(out).replace('\n', ' ')
        line = _LANG_FLAG.sub('', line)
        return ' '.join(w.replace('_', '') for w in line.split())

    def phonemes(self, text, voice):
        with self._lock:
            parts = []
            for piece in _MARKS.split(text):
                if not piece:
                    continue
                if _MARKS.fullmatch(piece):
                    # keep the mark's own spacing, which Kokoro reads as rhythm
                    parts.append(re.sub(r'\s+', ' ', piece))
                elif piece.strip():
                    parts.append(self._chunk(piece, voice))
            return re.sub(r' +', ' ', ''.join(parts)).strip()


class Kokoro:
    def __init__(self, model, voices, vocab):
        import onnxruntime as ort
        opts = ort.SessionOptions()
        opts.log_severity_level = 3
        self.sess = ort.InferenceSession(model, sess_options=opts, providers=['CPUExecutionProvider'])
        self.inputs = {i.name: i.type for i in self.sess.get_inputs()}
        self.tokens_input = 'input_ids' if 'input_ids' in self.inputs else 'tokens'
        with open(vocab, encoding='utf-8') as f:
            self.vocab = json.load(f)
        self._voices_path = voices
        self._voices = {}
        self.phonemizer = Phonemizer()

    def style(self, name):
        if name not in self._voices:
            with zipfile.ZipFile(self._voices_path) as z, z.open(name + '.npy') as f:
                self._voices[name] = np.load(f)
        return self._voices[name]

    def _batches(self, phonemes):
        """Cut at sentence ends, then clause marks, then spaces, under the token limit."""
        out = []
        for sentence in _SENTENCE_END.split(phonemes):
            while len(sentence) > MAX_TOKENS:
                cut = max(sentence.rfind(m, 0, MAX_TOKENS) for m in ',;:—')
                if cut <= 0:
                    cut = sentence.rfind(' ', 0, MAX_TOKENS)
                if cut <= 0:
                    cut = MAX_TOKENS - 1
                out.append(sentence[:cut + 1].strip())
                sentence = sentence[cut + 1:]
            if sentence.strip():
                out.append(sentence.strip())
        return out

    def speak(self, text, voice, espeak_voice, speed=1.0):
        """Yield float32 audio sentence by sentence, so playback can start early."""
        phonemes = self.phonemizer.phonemes(text, espeak_voice)
        style = self.style(voice)
        for batch in self._batches(phonemes):
            tokens = [t for t in map(self.vocab.get, batch) if t is not None]
            if not tokens:
                continue
            feed = {
                self.tokens_input: np.array([[0, *tokens, 0]], dtype=np.int64),
                'style': np.asarray(style[min(len(tokens), len(style)) - 1], dtype=np.float32),
                'speed': np.array([speed], dtype=np.float32),
            }
            audio = np.asarray(self.sess.run(None, feed)[0], dtype=np.float32).ravel()
            yield _trim(audio)


def _trim(audio, floor=0.01, pad=1200):
    loud = np.flatnonzero(np.abs(audio) > floor)
    if not loud.size:
        return audio[:0]
    return audio[max(0, loud[0] - pad):loud[-1] + pad]
