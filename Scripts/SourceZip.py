"""Make an editable Windows project archive without engine caches or player data."""
from pathlib import Path
from zipfile import ZIP_DEFLATED, ZipFile

root = Path(__file__).resolve().parents[1]
dest = root / "Builds/Beet64-Source.zip"
dest.parent.mkdir(exist_ok=True)
include = (
    "Beet64.uproject", "README.md", "Play.txt", ".gitignore", ".gitattributes", "Build/Windows/Application.ico",
    "Config/*.ini", "Source/**/*.cs", "Source/**/*.cpp", "Source/**/*.h",
    "Content/**/*.umap", "Content/**/*.uasset", "Content/Garden/*.bin", "Content/Garden/*.png",
    "Art/*.blood", "Art/*.glb", "Art/Fonts/*.ttf", "Art/Fonts/*.txt", "Art/Licenses/*.txt",
    "Scripts/*.ps1", "Scripts/*.py", "Tests/*.cpp", "Tests/*.h",
    "assets/*.png", "assets/*.jpg", "assets/*.svg",
)
paths = set()
for pattern in include:
    files = list(root.glob(pattern))
    if not files:
        raise FileNotFoundError(pattern)
    paths.update(files)

# The imported music is already in Content. Include the original recordings
# when available, so the loop edit can be repeated with Mix.py.
masters = list(root.glob("Art/Masters/music-*.wav"))
if masters and len(masters) != 10:
    raise ValueError("Expected the ten original recordings")
paths.update(masters)
for folder, count in (("Content/Art/Canvases", 24), ("Content/Audio", 21)):
    if len(list((root / folder).glob("*.uasset"))) != count:
        raise ValueError("Incomplete assets in " + folder)

temp = dest.with_suffix(".zip.tmp")
with ZipFile(temp, "w", ZIP_DEFLATED, compresslevel=5) as source:
    for path in sorted(paths):
        if not path.is_file() or not path.resolve().is_relative_to(root):
            raise ValueError(path)
        source.write(path, "Beet64/" + path.relative_to(root).as_posix())
with ZipFile(temp) as source:
    if source.testzip() or len(source.infolist()) != len(paths):
        raise ValueError("Source ZIP verification failed")
temp.replace(dest)
print(f"Verified {len(paths)} files including {len(masters)} original recordings in {dest}")
