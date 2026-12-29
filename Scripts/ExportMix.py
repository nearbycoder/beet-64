"""Recover the uncompressed mix directly from the game assets for the video."""
from pathlib import Path
import unreal as u

destination = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir()))/"Footage/Audio"
destination.mkdir(parents=True, exist_ok=True)
for asset_name in u.EditorAssetLibrary.list_assets("/Game/Audio", recursive=False):
    sound = u.EditorAssetLibrary.load_asset(asset_name)
    if not isinstance(sound, u.SoundWave):
        continue
    target = destination / (sound.get_name()+".wav")
    task = u.AssetExportTask()
    for k, value in dict(object=sound, filename=str(target), automated=True, prompt=False,
                         replace_identical=True, write_empty_files=False).items():
        task.set_editor_property(k, value)
    if not u.Exporter.run_asset_export_task(task) or not target.is_file():
        raise RuntimeError("Cannot export " + asset_name)
    u.log("BeetMix " + target.name)
