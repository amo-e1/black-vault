import os
import unreal

"""
Import the CC0 Poly Haven FBX rock assets downloaded by:
    Tools/windows/download_polyhaven_rocks.ps1

Run from Unreal Editor's Python console or Execute Python Script.
Downloaded source files remain local under ExternalAssets/PolyHaven, outside the Unreal Content folder.
Imported Unreal assets are saved under /Game/BVAssets/External/PolyHaven.
"""

PROJECT_DIR = unreal.Paths.project_dir()
SOURCE_ROOT = os.path.join(PROJECT_DIR, "ExternalAssets", "PolyHaven")
DESTINATION_ROOT = "/Game/BVAssets/External/PolyHaven"

ASSET_IDS = (
    "namaqualand_cliff_01",
    "namaqualand_cliff_02",
    "namaqualand_boulder_03",
)


def import_one_asset(asset_id):
    source_folder = os.path.join(SOURCE_ROOT, asset_id)
    fbx_path = os.path.join(source_folder, asset_id + ".fbx")
    if not os.path.isfile(fbx_path):
        raise FileNotFoundError(
            "Missing FBX: {}. Run the PowerShell downloader first.".format(fbx_path)
        )

    destination = DESTINATION_ROOT + "/" + asset_id
    unreal.EditorAssetLibrary.make_directory(destination)

    options = unreal.FbxImportUI()
    options.set_editor_property("import_as_skeletal", False)
    options.set_editor_property("import_mesh", True)
    options.set_editor_property("import_materials", True)
    options.set_editor_property("import_textures", True)
    try:
        options.set_editor_property("mesh_type_to_import", unreal.FBXImportType.FBXIT_STATIC_MESH)
    except Exception:
        unreal.log_warning("Using editor default FBX mesh type for {}.".format(asset_id))

    task = unreal.AssetImportTask()
    task.set_editor_property("filename", fbx_path)
    task.set_editor_property("destination_path", destination)
    task.set_editor_property("automated", True)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("save", True)
    task.set_editor_property("options", options)

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    imported_paths = task.get_editor_property("imported_object_paths") or []
    if not imported_paths:
        raise RuntimeError("Unreal reported no imported objects for {}.".format(asset_id))

    unreal.log("Imported {} into {}:".format(asset_id, destination))
    for object_path in imported_paths:
        unreal.log("  " + str(object_path))
    return imported_paths


def main():
    all_imported = []
    for asset_id in ASSET_IDS:
        all_imported.extend(import_one_asset(asset_id))

    unreal.EditorAssetLibrary.save_directory(DESTINATION_ROOT, only_if_is_dirty=False)
    unreal.log("BLACK VAULT import complete: {} imported objects.".format(len(all_imported)))
    unreal.log("Credit: Poly Haven and its contributing artists, CC0 1.0.")


if __name__ == "__main__":
    main()
