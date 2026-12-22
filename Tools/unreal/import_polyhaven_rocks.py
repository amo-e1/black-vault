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

TEXTURE_ASSETS = {
    "gravel_road": ("diffuse", "normal", "roughness", "ao"),
    "sand_01": ("diffuse", "normal", "roughness", "ao"),
}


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

    # Produce one predictable StaticMesh per FBX so C++ can load a stable object path.
    options.set_editor_property("override_full_name", True)
    static_mesh_data = options.get_editor_property("static_mesh_import_data")
    static_mesh_data.set_editor_property("combine_meshes", True)
    try:
        static_mesh_data.set_editor_property("import_mesh_lods", True)
    except Exception:
        unreal.log_warning("FBX LOD import is unavailable in this editor build; leaving the default.")
    static_mesh_data.set_editor_property("auto_generate_collision", True)
    static_mesh_data.set_editor_property("generate_lightmap_u_vs", True)
    options.set_editor_property("static_mesh_import_data", static_mesh_data)

    task = unreal.AssetImportTask()
    task.set_editor_property("filename", fbx_path)
    task.set_editor_property("destination_path", destination)
    task.set_editor_property("destination_name", asset_id)
    task.set_editor_property("automated", True)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("save", True)
    task.set_editor_property("options", options)

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    imported_paths = task.get_editor_property("imported_object_paths") or []
    if not imported_paths:
        raise RuntimeError("Unreal reported no imported objects for {}.".format(asset_id))

    static_mesh_paths = []
    for object_path in imported_paths:
        imported_asset = unreal.load_asset(str(object_path))
        if isinstance(imported_asset, unreal.StaticMesh):
            static_mesh_paths.append(str(object_path))

    if not static_mesh_paths:
        raise RuntimeError("FBX import for {} returned no StaticMesh assets: {}".format(asset_id, imported_paths))

    expected_path = destination + "/" + asset_id + "." + asset_id
    if expected_path not in static_mesh_paths:
        raise RuntimeError(
            "Expected deterministic mesh path {} but Unreal imported: {}".format(
                expected_path, static_mesh_paths
            )
        )

    unreal.log("Imported {} into {} as {}:".format(asset_id, destination, expected_path))
    for object_path in imported_paths:
        unreal.log("  " + str(object_path))
    return static_mesh_paths



def import_texture_set(asset_id, map_names):
    source_folder = os.path.join(SOURCE_ROOT, asset_id)
    destination = DESTINATION_ROOT + "/" + asset_id
    unreal.EditorAssetLibrary.make_directory(destination)
    imported_paths = []

    for map_name in map_names:
        source_file = None
        for extension in ("jpg", "png", "exr"):
            candidate = os.path.join(source_folder, "{}_{}.{}".format(asset_id, map_name, extension))
            if os.path.isfile(candidate):
                source_file = candidate
                break

        if source_file is None:
            if map_name == "ao":
                unreal.log_warning("Optional AO map not present for {}.".format(asset_id))
                continue
            raise FileNotFoundError(
                "Missing required {} map for {}. Run the Poly Haven downloader first.".format(
                    map_name, asset_id
                )
            )

        task = unreal.AssetImportTask()
        task.set_editor_property("filename", source_file)
        task.set_editor_property("destination_path", destination)
        texture_name = os.path.splitext(os.path.basename(source_file))[0]
        task.set_editor_property("destination_name", texture_name)
        task.set_editor_property("automated", True)
        task.set_editor_property("replace_existing", True)
        task.set_editor_property("save", True)
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])

        texture_path = destination + "/" + texture_name + "." + texture_name
        texture = unreal.load_asset(texture_path)
        if texture is None:
            raise RuntimeError("Imported texture cannot be loaded: " + texture_path)

        texture.set_editor_property("srgb", map_name == "diffuse")
        try:
            compression = (
                unreal.TextureCompressionSettings.TC_NORMALMAP
                if map_name == "normal"
                else unreal.TextureCompressionSettings.TC_MASKS
            )
            texture.set_editor_property("compression_settings", compression)
        except Exception:
            unreal.log_warning("Could not override compression settings for {}.".format(texture_path))

        unreal.EditorAssetLibrary.save_loaded_asset(texture)
        imported_paths.append(texture_path)
        unreal.log("Imported PBR map: " + texture_path)

    return imported_paths


def main():
    imported_meshes = {}
    for asset_id in ASSET_IDS:
        imported_meshes[asset_id] = import_one_asset(asset_id)

    unreal.EditorAssetLibrary.save_directory(DESTINATION_ROOT, only_if_is_dirty=False)

    report_path = os.path.join(SOURCE_ROOT, "POLYHAVEN_IMPORTED_MESH_PATHS.txt")
    with open(report_path, "w", encoding="utf-8") as report:
        report.write("BLACK VAULT - imported Poly Haven StaticMesh paths\n")
        report.write("Use these exact object paths when assigning meshes to the mountain entrance.\n\n")
        for asset_id, object_paths in imported_meshes.items():
            report.write(asset_id + "\n")
            for object_path in object_paths:
                report.write("  " + object_path + "\n")
            report.write("\n")

    imported_textures = {}
    for asset_id, map_names in TEXTURE_ASSETS.items():
        imported_textures[asset_id] = import_texture_set(asset_id, map_names)

    unreal.EditorAssetLibrary.save_directory(DESTINATION_ROOT, only_if_is_dirty=False)
    total_meshes = sum(len(paths) for paths in imported_meshes.values())
    total_textures = sum(len(paths) for paths in imported_textures.values())
    unreal.log("BLACK VAULT import complete: {} StaticMesh assets and {} PBR textures.".format(
        total_meshes, total_textures
    ))
    unreal.log("Exact imported paths recorded in: " + report_path)
    unreal.log("Credit: Poly Haven and its contributing artists, CC0 1.0.")


if __name__ == "__main__":
    main()
