"""Bundle the UAT-staged Win64 game, verified content, player guide and notices."""
from pathlib import Path, PurePosixPath
import shutil
from zipfile import ZipFile, ZIP_DEFLATED

root = Path(__file__).resolve().parents[1]
stage = root / "Builds/Windows"
archive = root / "Builds/Beet64-Windows.zip"
path = stage / "Manifest_NonUFSFiles_Win64.txt"
files = {PurePosixPath(line.split("\t")[0].replace("\\", "/"))
         for line in path.read_text(encoding="utf-8-sig").splitlines() if line}
paks = stage / "Beet64/Content/Paks"
expected = ["Beet64-Windows.pak", "Beet64-Windows.ucas", "Beet64-Windows.utoc", "global.ucas", "global.utoc"]
for name in expected:
    files.add(PurePosixPath((paks/name).relative_to(stage)))
for item in ["Beet64.exe", "Beet64/Binaries/Win64/Beet64-Win64-Shipping.exe",
             "NOTICES.txt", "Engine/Extras/Redist/en-us/vc_redist.x64.exe"]:
    if PurePosixPath(item) not in files:
        raise RuntimeError("UAT manifest is missing " + item)

extras = {
    "Play.txt": root/"Play.txt",
    "Controls.png": root/"assets/Controls.png",
    "Licenses/Fredoka-OFL.txt": root/"Art/Fonts/fredoka-OFL.txt",
    "Licenses/TitanOne-OFL.txt": root/"Art/Fonts/titanone-OFL.txt",
    "Licenses/Bloodshot-MIT.txt": root/"Art/Licenses/Bloodshot-MIT.txt",
}
for dest, source in extras.items():
    (stage/dest).parent.mkdir(parents=True, exist_ok=True)
    shutil.copy2(source, stage/dest)
    files.add(PurePosixPath(dest))

for relative in files:
    source = (stage / relative).resolve()
    if (not source.is_file() or not source.is_relative_to(stage.resolve())
            or ".." in relative.parts or relative.is_absolute()
            or {"Saved", "SlateDebug"}.intersection(relative.parts)
            or source.suffix.lower() in (".log", ".pdb", ".sav", ".dmp")):
        raise ValueError(f"Invalid file in package: {relative}")

temp = archive.with_suffix(".zip.tmp")
with ZipFile(temp, "w", ZIP_DEFLATED, compresslevel=6) as output:
    for relative in sorted(files):
        output.write(stage / relative, "Beet 64/" + relative.as_posix())
with ZipFile(temp) as packed:
    bad = packed.testzip()
    if bad or len(packed.namelist()) != len(files):
        raise RuntimeError(f"Archive verification failed ({bad})")
temp.replace(archive)
print(f"{len(files)} files verified. {archive} ({archive.stat().st_size / (1<<20):.1f} MiB)")
