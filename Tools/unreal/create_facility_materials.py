import unreal

"""
Run from Unreal Editor's Python console or Execute Python Script.
Creates a small, original BLACK VAULT material set. Safe to rerun.
"""

PACKAGE_PATH = "/Game/BVAssets/Materials"
ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()


def make_or_load_material(asset_name):
    object_path = f"{PACKAGE_PATH}/{asset_name}.{asset_name}"
    material = unreal.load_asset(object_path)
    if material is None:
        material = ASSET_TOOLS.create_asset(
            asset_name,
            PACKAGE_PATH,
            unreal.Material,
            unreal.MaterialFactoryNew(),
        )
    if material is None:
        raise RuntimeError(f"Could not create material: {object_path}")

    for expression in unreal.MaterialEditingLibrary.get_material_expressions(material):
        unreal.MaterialEditingLibrary.delete_material_expression(material, expression)
    return material


def scalar_node(material, value, x, y):
    node = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionConstant, x, y
    )
    node.set_editor_property("r", float(value))
    return node


def color_node(material, rgb, x, y):
    node = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionConstant3Vector, x, y
    )
    node.set_editor_property(
        "constant",
        unreal.LinearColor(float(rgb[0]), float(rgb[1]), float(rgb[2]), 1.0),
    )
    return node


def vector_parameter_node(material, parameter_name, default_rgb, x, y):
    node = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionVectorParameter, x, y
    )
    node.set_editor_property("parameter_name", parameter_name)
    node.set_editor_property(
        "default_value",
        unreal.LinearColor(
            float(default_rgb[0]), float(default_rgb[1]), float(default_rgb[2]), 1.0
        ),
    )
    return node


def connect(material, expression, output, property_name):
    unreal.MaterialEditingLibrary.connect_material_property(
        expression, output, property_name
    )


def save(material):
    unreal.MaterialEditingLibrary.recompile_material(material)
    unreal.EditorAssetLibrary.save_loaded_asset(material)



def texture_sample(material, object_path, parameter_name, x, y, uv, sampler_type):
    texture = unreal.load_asset(object_path)
    if texture is None:
        unreal.log_warning("PBR texture not found; retaining fallback material nodes: " + object_path)
        return None
    expression = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionTextureSampleParameter2D, x, y
    )
    expression.set_editor_property("parameter_name", parameter_name)
    expression.set_editor_property("texture", texture)
    try:
        expression.set_editor_property("sampler_type", sampler_type)
    except Exception:
        pass
    unreal.MaterialEditingLibrary.connect_material_expressions(uv, "", expression, "UVs")
    return expression


def add_pbr_ground_maps(material, asset_id, tile_u, tile_v):
    texture_root = "/Game/BVAssets/External/PolyHaven/" + asset_id
    uv = unreal.MaterialEditingLibrary.create_material_expression(
        material, unreal.MaterialExpressionTextureCoordinate, -900, 420
    )
    uv.set_editor_property("u_tiling", float(tile_u))
    uv.set_editor_property("v_tiling", float(tile_v))

    diffuse = texture_sample(
        material, texture_root + "/" + asset_id + "_diffuse." + asset_id + "_diffuse",
        "BaseColor", -620, 0, uv, unreal.MaterialSamplerType.SAMPLERTYPE_COLOR
    )
    normal = texture_sample(
        material, texture_root + "/" + asset_id + "_normal." + asset_id + "_normal",
        "Normal", -620, 220, uv, unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL
    )
    roughness = texture_sample(
        material, texture_root + "/" + asset_id + "_roughness." + asset_id + "_roughness",
        "Roughness", -620, 440, uv, unreal.MaterialSamplerType.SAMPLERTYPE_GRAYSCALE
    )
    ao = texture_sample(
        material, texture_root + "/" + asset_id + "_ao." + asset_id + "_ao",
        "AmbientOcclusion", -620, 660, uv, unreal.MaterialSamplerType.SAMPLERTYPE_GRAYSCALE
    )
    if diffuse:
        vertex_color = unreal.MaterialEditingLibrary.create_material_expression(
            material, unreal.MaterialExpressionVertexColor, -360, 40
        )
        multiply = unreal.MaterialEditingLibrary.create_material_expression(
            material, unreal.MaterialExpressionMultiply, -120, 40
        )
        unreal.MaterialEditingLibrary.connect_material_expressions(
            diffuse, "RGB", multiply, "A"
        )
        unreal.MaterialEditingLibrary.connect_material_expressions(
            vertex_color, "RGB", multiply, "B"
        )
        output_names = unreal.MaterialEditingLibrary.get_material_expression_output_names(multiply)
        if not output_names:
            raise RuntimeError("Could not resolve the material output pin for terrain vertex-colour tint.")
        connect(material, multiply, output_names[0], unreal.MaterialProperty.MP_BASE_COLOR)
    if normal:
        connect(material, normal, "RGB", unreal.MaterialProperty.MP_NORMAL)
    if roughness:
        connect(material, roughness, "R", unreal.MaterialProperty.MP_ROUGHNESS)
    if ao:
        connect(material, ao, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)


# Matte dark concrete: walls and structural surfaces.
concrete = make_or_load_material("M_BV_Concrete")
concrete.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
concrete.set_editor_property("shading_model", unreal.MaterialShadingModel.DEFAULT_LIT)
concrete_color = color_node(concrete, (0.075, 0.088, 0.10), -500, 0)
concrete_metal = scalar_node(concrete, 0.04, -500, 180)
concrete_rough = scalar_node(concrete, 0.88, -500, 320)
connect(concrete, concrete_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(concrete, concrete_metal, "R", unreal.MaterialProperty.MP_METALLIC)
connect(concrete, concrete_rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
save(concrete)

# Coated industrial metal: frames, consoles and equipment housings.
metal = make_or_load_material("M_BV_DarkMetal")
metal.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
metal.set_editor_property("shading_model", unreal.MaterialShadingModel.DEFAULT_LIT)
metal_color = color_node(metal, (0.018, 0.026, 0.034), -500, 0)
metal_metal = scalar_node(metal, 0.78, -500, 180)
metal_rough = scalar_node(metal, 0.34, -500, 320)
connect(metal, metal_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(metal, metal_metal, "R", unreal.MaterialProperty.MP_METALLIC)
connect(metal, metal_rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
save(metal)

# Tinted translucent glazing for the sliding access doors.
glass = make_or_load_material("M_BV_Glass")
glass.set_editor_property("blend_mode", unreal.BlendMode.TRANSLUCENT)
glass.set_editor_property("shading_model", unreal.MaterialShadingModel.DEFAULT_LIT)
glass.set_editor_property("two_sided", True)
glass_color = color_node(glass, (0.12, 0.24, 0.29), -500, 0)
glass_metal = scalar_node(glass, 0.22, -500, 180)
glass_rough = scalar_node(glass, 0.12, -500, 320)
glass_opacity = scalar_node(glass, 0.22, -500, 460)
connect(glass, glass_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(glass, glass_metal, "R", unreal.MaterialProperty.MP_METALLIC)
connect(glass, glass_rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
connect(glass, glass_opacity, "R", unreal.MaterialProperty.MP_OPACITY)
save(glass)

# Dark luminous face for button/screen placeholders.
screen = make_or_load_material("M_BV_ScreenGlow")
screen.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
screen.set_editor_property("shading_model", unreal.MaterialShadingModel.UNLIT)
screen_color = color_node(screen, (0.005, 0.025, 0.038), -500, 0)
screen_emissive = vector_parameter_node(screen, "GlowTint", (0.01, 0.22, 0.31), -500, 180)
connect(screen, screen_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(screen, screen_emissive, "RGB", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
save(screen)

desert = make_or_load_material("M_BV_DesertGround")
desert.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
desert.set_editor_property("shading_model", unreal.MaterialShadingModel.DEFAULT_LIT)
desert_color = color_node(desert, (0.34, 0.245, 0.135), -500, 0)
desert_metal = scalar_node(desert, 0.0, -500, 180)
desert_rough = scalar_node(desert, 0.96, -500, 320)
connect(desert, desert_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(desert, desert_metal, "R", unreal.MaterialProperty.MP_METALLIC)
connect(desert, desert_rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
add_pbr_ground_maps(desert, "sand_01", 70.0, 105.0)
save(desert)

road = make_or_load_material("M_BV_GravelRoad")
road.set_editor_property("blend_mode", unreal.BlendMode.OPAQUE)
road.set_editor_property("shading_model", unreal.MaterialShadingModel.DEFAULT_LIT)
road_color = color_node(road, (0.085, 0.075, 0.060), -500, 0)
road_metal = scalar_node(road, 0.0, -500, 180)
road_rough = scalar_node(road, 0.94, -500, 320)
connect(road, road_color, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
connect(road, road_metal, "R", unreal.MaterialProperty.MP_METALLIC)
connect(road, road_rough, "R", unreal.MaterialProperty.MP_ROUGHNESS)
add_pbr_ground_maps(road, "gravel_road", 26.0, 2.5)
save(road)

unreal.log("BLACK VAULT material set created: Concrete, DarkMetal, Glass, ScreenGlow, DesertGround, GravelRoad")
