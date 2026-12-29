"""Choose compatible audio seams and write equal-power loops for the cook."""
from pathlib import Path
import shutil
import numpy as np
from scipy.io import wavfile

root = Path(__file__).resolve().parents[1]
out = root / ".tools/Mix"
out.mkdir(parents=True, exist_ok=True)
for file in (root / ".tools/bloodshot/target").glob("*.wav"):
    shutil.copyfile(file, out / file.name)
for name, master in [("Farm", "music-80s-9f743fbf31b8.wav"),
                     ("Honey", "music-75s-bb474cbcae0b.wav"),
                     ("Moon", "music-80s-24a1cbd1d35c.wav"),
                     ("Castle", "music-75s-a1c74cef5fe2.wav"),
                     ("Tide", "music-72s-f86dbb808dcf.wav"),
                     ("Frost", "music-72s-1ebfdeee8a4a.wav"),
                     ("Ember", "music-72s-3f928a39b687.wav"),
                     ("Cloud", "music-72s-876295373f02.wav"),
                     ("Twilight", "music-72s-be789ecc1d73.wav"),
                     ("Duel", "music-60s-f09ccf20a24f.wav")]:
    sr, data = wavfile.read(root / "Art/Masters" / master)
    x = data.astype(np.float32) / 32768
    assert sr == 48000 and x.shape[1] == 2
    # Align spectral content and transients near the start and end of the
    # recording. Cross the chosen windows in a single continuous PCM buffer.
    mono = x.mean(1)
    mag = np.abs(np.fft.rfft(mono.reshape(-1, 960)*np.hanning(960)))
    spectrum = np.log1p(mag[:, :168].reshape(len(mag), 42, 4).sum(2))
    spectrum -= spectrum.mean(0)
    length = 55
    best = None
    for start in range(0, 161):
        choices = np.arange(len(spectrum)-length-202, len(spectrum)-length)
        diff = spectrum[choices[:,None]+np.arange(length)]-spectrum[start:start+length]
        scores = np.mean(diff**2, axis=(1,2)) + (start + len(spectrum)-length-choices)*.0004
        idx = scores.argmin()
        proposal = (scores[idx], start, choices[idx])
        if best is None or proposal < best:
            best = proposal
    _, start, end = best
    a, b, n = start*960, end*960, length*960
    t = np.linspace(0, np.pi*.5, n, dtype=np.float32)[:,None]
    seam = x[b:b+n]*np.cos(t) + x[a:a+n]*np.sin(t)
    mix = np.concatenate([x[a+n:b], seam])
    gain = min(.89/np.max(abs(mix)), .081 / np.sqrt((mix**2).mean()))
    wavfile.write(out/(name+".wav"), sr, np.round(mix*gain*32767).astype(np.int16))

for path in sorted(out.glob("*.wav")):
    sr, data = wavfile.read(path)
    x = data.astype(np.float32)/32768
    peak = np.max(abs(x))
    rms = np.sqrt((x*x).mean())
    assert .001 < rms < .6 and peak < 1.0
    print(f"{path.stem:9s} {len(x)/sr:.3f}s  peak {20*np.log10(peak):.1f} dB  RMS {20*np.log10(rms):.1f} dB  join {abs(x[0]-x[-1]).max():.5f}")
