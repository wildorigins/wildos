"""Where Wild OS speech keeps its files, what it downloads and which voices it offers."""

import os

DATA = os.environ.get('WILDOS_SPEECH_DATA', '/var/lib/wildos-speech')
LIB = os.path.dirname(os.path.abspath(__file__))

# Microsoft's own build of ONNX Runtime: Debian's runs Kokoro about four
# times slower. Only the Python binding is kept, which carries the whole
# runtime; it is built for Python 3.13, trixie's Python.
ORT_VERSION = '1.32.0'
ORT_DIR = os.path.join(DATA, 'onnxruntime-' + ORT_VERSION)
MODEL = os.path.join(DATA, 'kokoro-v1.0.int8.onnx')
VOICES = os.path.join(DATA, 'voices-v1.0.bin')
VOCAB = os.path.join(LIB, 'vocab.json')

DOWNLOADS = [
    {
        'name': 'onnxruntime-1.32.0-cp313-cp313-manylinux_2_28_x86_64.whl',
        'url': 'https://files.pythonhosted.org/packages/92/74/1f7c51522822e93aa91f633ebcd75688e2deebeca5901b2e6da8a8c5ad7c/onnxruntime-1.32.0-cp313-cp313-manylinux_2_28_x86_64.whl',
        'sha256': '02ea12a28c069ea8510093d95a7f6ff8126bfd9fc5c0d3381c03b80fb2b424ba',
        'size': 27780404,
        'unpack': ORT_DIR,
    },
    {
        'name': 'kokoro-v1.0.int8.onnx',
        'url': 'https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0/kokoro-v1.0.int8.onnx',
        'sha256': '6e742170d309016e5891a994e1ce1559c702a2ccd0075e67ef7157974f6406cb',
        'size': 92361271,
        'path': MODEL,
    },
    {
        'name': 'voices-v1.0.bin',
        'url': 'https://github.com/thewh1teagle/kokoro-onnx/releases/download/model-files-v1.0/voices-v1.0.bin',
        'sha256': 'bca610b8308e8d99f32e6fe4197e7ec01679264efed0cac9140fe9c29f1fbf7d',
        'size': 28214398,
        'path': VOICES,
    },
]

# Written last by speech-fetch, so its presence means every file is in place.
READY = os.path.join(DATA, 'ready-' + ORT_VERSION)

# Name shown to apps, Kokoro voice, language, gender. British first: Wild
# OS's default English is en-GB. Italian on trial (D165), as eSpeak's
# phonemes are what Kokoro was trained on for it; Kokoro's other languages
# wait until each has been listened to.
VOICE_TABLE = [
    ('Emma', 'bf_emma', 'en-GB', 'female'),
    ('Isabella', 'bf_isabella', 'en-GB', 'female'),
    ('Alice', 'bf_alice', 'en-GB', 'female'),
    ('Lily', 'bf_lily', 'en-GB', 'female'),
    ('George', 'bm_george', 'en-GB', 'male'),
    ('Fable', 'bm_fable', 'en-GB', 'male'),
    ('Lewis', 'bm_lewis', 'en-GB', 'male'),
    ('Daniel', 'bm_daniel', 'en-GB', 'male'),
    ('Heart', 'af_heart', 'en-US', 'female'),
    ('Bella', 'af_bella', 'en-US', 'female'),
    ('Nicole', 'af_nicole', 'en-US', 'female'),
    ('Sarah', 'af_sarah', 'en-US', 'female'),
    ('Nova', 'af_nova', 'en-US', 'female'),
    ('Sky', 'af_sky', 'en-US', 'female'),
    ('Michael', 'am_michael', 'en-US', 'male'),
    ('Fenrir', 'am_fenrir', 'en-US', 'male'),
    ('Puck', 'am_puck', 'en-US', 'male'),
    ('Adam', 'am_adam', 'en-US', 'male'),
    ('Sara', 'if_sara', 'it', 'female'),
    ('Nicola', 'im_nicola', 'it', 'male'),
]

DEFAULTS = {
    ('en-GB', 'female'): 'Emma',
    ('en-GB', 'male'): 'George',
    ('en-US', 'female'): 'Heart',
    ('en-US', 'male'): 'Michael',
    ('it', 'female'): 'Sara',
    ('it', 'male'): 'Nicola',
}


def ready():
    return os.path.exists(READY)
