"""Vice Air optional offline host importer, GPL-3.0-or-later.
Original Fennec by MathGus. No voice files, downloads or accounts here.
"""
import hashlib
import json
import os
from pathlib import Path
import sys
import tempfile
import numpy as np
import soundfile as sf

def convert(pack, output):
    if not pack.is_dir() or not output.is_dir():
        raise ValueError("Choose a source pack and an existing, separate output folder.")
    final = output / "dj"
    if final.exists() or final.is_symlink():
        raise FileExistsError("The output already contains dj. Choose an empty output folder.")
    raw = (pack / "lines.json").read_bytes()
    if len(raw) > 512_000:
        raise ValueError("Unexpected lines.json size.")
    lines = json.loads(raw)
    reference = pack / "voice.wav"
    if reference.stat().st_size > 32_000_000:
        raise ValueError("Unexpected pack size.")
    voice_id = hashlib.sha256(reference.read_bytes()).hexdigest()
    with tempfile.TemporaryDirectory(dir=output, prefix="vice-air-") as tmp:
        stage = Path(tmp) / "dj"
        stage.mkdir()
        for family, count in (("general", 100), ("news", 40)):
            if not isinstance(lines[family], list) or len(lines[family]) != count:
                raise ValueError("Use the pack revision in START HERE.txt.")
            for number, text in enumerate(lines[family], 1):
                name = hashlib.sha256(f"{voice_id}|0.8|{text}".encode()).hexdigest()[:16]
                source = pack / "audio" / (name + ".opus")
                if source.stat().st_size > 4_000_000:
                    raise ValueError("Unexpected recording size.")
                with sf.SoundFile(source) as stream:
                    if stream.samplerate != 48000 or stream.channels != 1 or not 2400 < len(stream) <= 48_000 * 12:
                        raise ValueError("Expected short mono 48 kHz recordings.")
                    samples = stream.read(dtype="float32", frames=48_000 * 12)
                if not np.all(np.isfinite(samples)) or np.max(np.abs(samples)) < 0.001:
                    raise ValueError("Invalid recording.")
                peak = float(np.max(np.abs(samples)))
                rms = float(np.sqrt(np.mean(np.square(samples))))
                samples *= min(0.7 / peak, 0.12 / rms, 4.0)
                ramp = np.linspace(0, 1, 240)
                samples[:240] *= ramp
                samples[-240:] *= ramp[::-1]
                pcm = np.rint(samples * 32767).astype("<i2")
                (stage / f"{family}-{number:03d}.pcm").write_bytes(pcm.tobytes())
        (stage / "CREDITS.txt").write_text(
            "The Fennec by MathGus, MathGus Radio. Converted locally from PR 80.\n"
            "https://github.com/kunaiss/GTA-6-Custom-Radio-Station/pull/80\n"
            "See the original pack for voice and tool credits. Keep these files local.\n",
            encoding="utf-8")
        if final.exists() or final.is_symlink():
            raise FileExistsError("Output already exists.")
        os.rename(stage, final)
    print("Created dj with 100 host lines and 40 returns. Follow START HERE.txt to install.")

if __name__ == "__main__":
    try:
        if len(sys.argv)==3:
            source, destination = map(Path, sys.argv[1:])
        elif len(sys.argv)==1:
            import tkinter
            from tkinter.filedialog import askdirectory
            root = tkinter.Tk()
            root.withdraw()
            src = askdirectory(title="Choose the mathgus folder containing lines.json")
            if not src:
                sys.exit(0)
            dest = askdirectory(title="Choose an empty output folder outside the game")
            if not dest:
                sys.exit(0)
            source, destination = Path(src), Path(dest)
        else:
            raise ValueError("Run with no arguments or supply the pack folder and output folder.")
        convert(source, destination)
    except (OSError, ValueError, RuntimeError, KeyError, TypeError) as error:
        print("Import stopped.", error, file=sys.stderr)
        sys.exit(1)
