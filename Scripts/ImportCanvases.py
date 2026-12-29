"""Import the 24 oils as sRGB BC7 textures with edge clamping and mipmaps."""
from pathlib import Path
import unreal as u

source = Path(u.Paths.convert_relative_path_to_full(u.Paths.project_saved_dir())) / "Canvases"
package = "/Game/Art/Canvases"
# Interchange stores an absolute workstation path in each factory node ID.
# The texture factory keeps the portable, project-relative source filename.
u.SystemLibrary.execute_console_command(None, "Interchange.FeatureFlags.Import.Enable 0")
tasks = []
for i in range(24):
    plate = source / f"Canvas{i}.png"
    if not plate.exists():
        raise FileNotFoundError(plate)
    task = u.AssetImportTask()
    for key, value in dict(filename=str(plate), destination_path=package, automated=True,
                           factory=u.TextureFactory(), replace_existing=True,
                           replace_existing_settings=True, save=False).items():
        task.set_editor_property(key, value)
    tasks.append(task)

u.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
for i, task in enumerate(tasks):
    path = task.get_editor_property("imported_object_paths")[0]
    tex = u.EditorAssetLibrary.load_asset(path)
    if not isinstance(tex, u.Texture2D) or tex.get_name() != f"Canvas{i}":
        raise RuntimeError(f"Missing painting {i}: {path}")
    tex.set_editor_property("srgb", True)
    # Procedural frame meshes have no offline texture-streaming bounds.
    # All 24 BC7 mip chains fit in 64 MiB and double as the live portal masks.
    tex.set_editor_property("never_stream", True)
    tex.set_editor_property("address_x", u.TextureAddress.TA_CLAMP)
    tex.set_editor_property("address_y", u.TextureAddress.TA_CLAMP)
    tex.set_editor_property("compression_settings", u.TextureCompressionSettings.TC_BC7)
    tex.set_editor_property("mip_gen_settings", u.TextureMipGenSettings.TMGS_SHARPEN2)
    if isinstance(tex.get_editor_property("asset_import_data"), u.InterchangeAssetImportData):
        raise RuntimeError(f"Expected project-relative texture import metadata on {path}")
    if not u.EditorAssetLibrary.save_loaded_asset(tex, False):
        raise RuntimeError(f"Could not save {path}")
    u.log("BeetCanvas " + path)
