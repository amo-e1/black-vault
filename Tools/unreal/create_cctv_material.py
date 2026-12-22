import unreal

# Run this script from Unreal Editor Python after enabling the Python Editor Script Plugin.
# It creates the emissive material required for the runtime CCTV render-target feeds.

ASSET_PATH = "/Game/BVAssets/Materials/M_BV_CCTV"
PACKAGE_PATH = "/Game/BVAssets/Materials"
ASSET_NAME = "M_BV_CCTV"

asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
material = unreal.load_asset(ASSET_PATH)

if material is None:
    factory = unreal.MaterialFactoryNew()
    material = asset_tools.create_asset(ASSET_NAME, PACKAGE_PATH, unreal.Material, factory)

if material is None:
    raise RuntimeError("Could not create M_BV_CCTV material")

material.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
material.set_editor_property("shading_model", unreal.MaterialShadingModel.UNLIT)

expressions = unreal.MaterialEditingLibrary.get_material_expressions(material)
for expression in expressions:
    unreal.MaterialEditingLibrary.delete_material_expression(material, expression)

feed = unreal.MaterialEditingLibrary.create_material_expression(
    material, unreal.MaterialExpressionTextureSampleParameter2D, -320, 0
)
feed.set_editor_property("parameter_name", "FeedTexture")
feed.set_editor_property("sampler_type", unreal.MaterialSamplerType.COLOR)
feed.set_editor_property("texture", unreal.load_asset("/Engine/EngineResources/DefaultTexture"))

unreal.MaterialEditingLibrary.connect_material_property(
    feed, "RGB", unreal.MaterialProperty.MP_EMISSIVE_COLOR
)
unreal.MaterialEditingLibrary.recompile_material(material)
unreal.EditorAssetLibrary.save_loaded_asset(material)

print("BLACK VAULT: created /Game/BVAssets/Materials/M_BV_CCTV")
print("Recompile the C++ project, then Play. The four command-room screens receive 512x288 live feeds at 4 FPS while power and displays are on.")
