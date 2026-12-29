"""Import the masters prepared by Mix.py with Unreal's sound factories."""
from pathlib import Path
import unreal as u

music = {"Farm", "Moon", "Honey", "Castle", "Tide", "Frost", "Ember", "Cloud", "Twilight", "Duel"}
todo = []
for p in (Path(u.Paths.convert_relative_path_to_full(u.Paths.project_dir())) / ".tools/Mix").glob("*.wav"):
    if u.EditorAssetLibrary.does_asset_exist("/Game/Audio/"+p.stem): continue
    t = u.AssetImportTask()
    for k, v in dict(filename=str(p), automated=True, destination_path="/Game/Audio",
                     replace_existing=True, save=True).items():
        t.set_editor_property(k, v)
    todo.append(t)
assert len(todo) <= 21
u.AssetToolsHelpers.get_asset_tools().import_asset_tasks(todo)
for t in todo:
    path = t.get_editor_property("imported_object_paths")[0]
    w = u.EditorAssetLibrary.load_asset(path)
    loop = w.get_name() in music
    w.set_editor_property("looping", loop)
    w.set_editor_property("compression_quality", 86 if loop else 92)
    u.EditorAssetLibrary.save_loaded_asset(w, False)
    u.log(f"BeetAudio {path} looping={loop}")
