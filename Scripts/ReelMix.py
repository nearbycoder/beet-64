"""Mix Beet 64's original score and timed in-engine sound events for a 60 Hz capture."""
from fractions import Fraction
from functools import lru_cache
from pathlib import Path
import re
import numpy as np
from scipy.io import wavfile
from scipy.signal import resample_poly

root = Path(__file__).resolve().parents[1]
out = root / "Saved/Footage"
log = (root / ".tools/Reel.log").read_bytes()
text = log.decode("utf-16" if log.startswith((b"\xff\xfe", b"\xfe\xff")) else "utf-8", errors="replace")
finish = re.search(r"Reel finish \| (\d+) game frames \| (\d+) written", text)
if not finish or finish[1] != finish[2]:
    raise ValueError("Unfinished game capture")
frames = int(finish[1])
if (out / "Reel.bgra").stat().st_size != frames * 1920 * 1080 * 4:
    raise ValueError("Incorrect frame count or size")
cues = re.findall(r"Reel SFX (\d+) (\w+) ([\d.]+) ([\d.]+)", text)
duel = re.search(r"Reel cut (\d+) Caldera Crucible", text)
if not duel or len(cues) < 20:
    raise ValueError("Missing cut or sound events")
rate = 48000
per_frame = rate // 60
count = frames * per_frame


@lru_cache(None)
def clip(name):
    path = out / "Audio" / (name + ".wav")
    if not path.exists():
        path = root / ".tools/Mix" / (name + ".wav")
    hz, data = wavfile.read(path)
    if hz != rate or data.ndim != 2 or data.shape[1] != 2 or data.dtype != np.int16:
        raise ValueError(f"Expected 48 kHz stereo PCM in {path}")
    return data.astype(np.float32) / 32768


# Keep the farm theme through the quick cuts, then bring in the boss theme.
mix = clip("Farm")[:count].copy()
cross = int(duel[1]) * per_frame - rate // 3
length = rate * 2 // 3
theta = np.linspace(0, np.pi / 2, length, dtype=np.float32)[:, None]
mix[cross:cross+length] *= np.cos(theta)
mix[cross+length:] = 0
fight = clip("Duel")[:count-cross].copy()
fight[:length] *= np.sin(theta)
mix[cross:] += fight
mix *= .69
effects = np.zeros_like(mix)
for frame, name, gain, pitch in cues:
    start = int(frame) * per_frame
    source = clip(name)
    speed = Fraction(pitch).limit_denominator(300)
    audio = resample_poly(source, speed.denominator, speed.numerator, axis=0)
    n = min(len(audio), count - start)
    if n > 0:
        effects[start:start+n] += audio[:n] * float(gain)

mix += effects
mix[:1200] *= np.linspace(0, 1, 1200)[:, None]
mix[-rate:] *= np.linspace(1, 0, rate)[:, None]
mix *= min(.88 / np.max(np.abs(mix)), .097 / np.sqrt(np.mean(mix**2)))
if not np.isfinite(mix).all() or np.abs(mix).max() > 1:
    raise ValueError("Invalid levels")
wavfile.write(out / "Reel.wav", rate, np.round(mix * 32767).astype(np.int16))
print(f"{frames} frames at 60 Hz, {count} stereo samples, {len(cues)} cues")
print(f"Peak {20*np.log10(np.max(np.abs(mix))):.2f} dBFS, RMS {20*np.log10(np.sqrt(np.mean(mix**2))):.2f} dBFS")
