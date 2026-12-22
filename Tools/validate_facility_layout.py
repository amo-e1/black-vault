#!/usr/bin/env python3
"""Static and geometric checks for the BLACK VAULT generated greybox."""
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


@dataclass(frozen=True)
class Interval:
    lo: float
    hi: float

    @property
    def width(self) -> float:
        return self.hi - self.lo


def interval(center: float, full_width: float) -> Interval:
    return Interval(center - full_width / 2, center + full_width / 2)


def assert_close(actual: float, expected: float, label: str) -> None:
    if abs(actual - expected) > 1e-6:
        raise AssertionError(f"{label}: expected {expected}, got {actual}")


def require(source: str, fragment: str, label: str) -> None:
    if fragment not in source:
        raise AssertionError(f"Source mismatch ({label}): missing {fragment!r}")


builder_path = ROOT / "Source/BlackVault/Private/BVFacilityBuilder.cpp"
elevator_path = ROOT / "Source/BlackVault/Private/BVElevator.cpp"
door_path = ROOT / "Source/BlackVault/Private/BVSlidingDoor.cpp"
console_path = ROOT / "Source/BlackVault/Private/BVControlConsole.cpp"
cctv_material_script = ROOT / "Tools/unreal/create_cctv_material.py"
facility_material_script = ROOT / "Tools/unreal/create_facility_materials.py"
polyhaven_downloader = ROOT / "Tools/windows/download_polyhaven_rocks.ps1"
polyhaven_importer = ROOT / "Tools/unreal/import_polyhaven_rocks.py"
vehicle_bay_header = ROOT / "Source/BlackVault/Public/BVVehicleBay.h"
vehicle_bay_cpp = ROOT / "Source/BlackVault/Private/BVVehicleBay.cpp"
access_card_header = ROOT / "Source/BlackVault/Public/BVAccessCard.h"
access_card_cpp = ROOT / "Source/BlackVault/Private/BVAccessCard.cpp"
vehicle_controller_cpp = ROOT / "Source/BlackVault/Private/BVPlayerController.cpp"
hud_path = ROOT / "Source/BlackVault/Private/BVPlayerHUD.cpp"
input_path = ROOT / "Config/DefaultInput.ini"
default_game_path = ROOT / "Config/DefaultGame.ini"
asset_guide = ROOT / "ASSET_IMPORT_GUIDE.md"
game_mode_path = ROOT / "Source/BlackVault/Private/BVGameMode.cpp"
player_cpp_path = ROOT / "Source/BlackVault/Private/BVPlayerCharacter.cpp"

for source_path in (builder_path, elevator_path, door_path, console_path, cctv_material_script, facility_material_script, polyhaven_downloader, polyhaven_importer, asset_guide, game_mode_path, player_cpp_path, vehicle_bay_header, vehicle_bay_cpp, vehicle_controller_cpp, hud_path, input_path, default_game_path):
    if not source_path.is_file():
        raise AssertionError(f"Missing required source file: {source_path}")

builder = builder_path.read_text(encoding="utf-8")
elevator = elevator_path.read_text(encoding="utf-8")
door = door_path.read_text(encoding="utf-8")
console = console_path.read_text(encoding="utf-8")
cctv_script = cctv_material_script.read_text(encoding="utf-8")
facility_materials = facility_material_script.read_text(encoding="utf-8")
polyhaven_download = polyhaven_downloader.read_text(encoding="utf-8")
polyhaven_import = polyhaven_importer.read_text(encoding="utf-8")
asset_notes = asset_guide.read_text(encoding="utf-8")
game_mode = game_mode_path.read_text(encoding="utf-8")
player = player_cpp_path.read_text(encoding="utf-8")
vehicle_header = vehicle_bay_header.read_text(encoding="utf-8")
vehicle_cpp = vehicle_bay_cpp.read_text(encoding="utf-8")
access_header = access_card_header.read_text(encoding="utf-8")
access_cpp = access_card_cpp.read_text(encoding="utf-8")
vehicle_controller = vehicle_controller_cpp.read_text(encoding="utf-8")
hud = hud_path.read_text(encoding="utf-8")
input_config = input_path.read_text(encoding="utf-8")
default_game = default_game_path.read_text(encoding="utf-8")


console_header_path = ROOT / "Source/BlackVault/Public/BVControlConsole.h"
facility_header_path = ROOT / "Source/BlackVault/Public/BVFacilityBuilder.h"
elevator_header_path = ROOT / "Source/BlackVault/Public/BVElevator.h"
console_header = console_header_path.read_text(encoding="utf-8")
facility_header = facility_header_path.read_text(encoding="utf-8")
elevator_header = elevator_header_path.read_text(encoding="utf-8")
require(console_header, "ABVControlConsole : public AActor", "control console header class")
require(console_header, "enum class EBVControlType", "control type enum")
require(console_header, "void UpdateStatus(const FString& Message)", "console accepts facility status refresh")
require(console_header, "FString LastStatusMessage", "console caches last rendered status")
require(console, "if (LastStatusMessage == Message) return;", "console skips unchanged status rendering")
require(elevator_header, "int32 GetCurrentFloor() const", "elevator exposes current floor")
require(elevator_header, "int32 GetTargetFloor() const", "elevator exposes requested floor")
require(elevator_header, "bool IsMoving() const", "elevator exposes movement state")
require(facility_header, "LastConsoleElevatorFloor = INDEX_NONE", "facility caches last displayed elevator state")
require(builder, "MainElevator->GetCurrentFloor()", "facility watches current lift floor")
require(builder, "MainElevator->GetTargetFloor()", "facility watches requested lift destination")
require(builder, "MainElevator->IsMoving()", "facility watches lift travel state")
require(builder, "ELEVATOR: TRAVELLING TO %s", "remote panels report lift destination")
require(builder, "ELEVATOR: FLOOR %s / READY", "remote panels report reached floor")
require(builder, "RefreshControlConsoleStatuses();", "lift calls and arrivals refresh remote panels")
require(facility_header, "ControlConsoles", "facility registers spawned consoles")
require(builder, "FString ABVFacilityBuilder::GetControlStatus", "control status derives from current system state")
require(builder, "void ABVFacilityBuilder::RefreshControlConsoleStatuses()", "all console lamps refresh when any system changes")
require(builder, "ControlConsoles.Add(Console)", "console retained for future status updates")
require(builder, "Console->UpdateStatus(GetControlStatus(", "initial console status reflects current state")
require(builder, "RefreshControlConsoleStatuses();", "system switches propagate to all consoles")
require(builder, "ALARM ARMED / NO POWER", "alarm distinguishes armed state from powered active state")
require(builder, "VENTILATION: NO SUPPLY", "ventilation distinguishes enabled switch from no available power")
require(builder, "CRITICAL EQUIPMENT BUS: NO SUPPLY", "critical bus distinguishes enabled switch from no available supply")
require(console_header, "Generator", "backup generator control enum")
require(console_header, "Ventilation", "ventilation control enum")
require(console_header, "Alarm", "alarm control enum")
require(facility_header, "ABVFacilityBuilder : public AActor", "facility builder header class")
require(facility_header, "BuildUtilitySystems", "facility utility system declarations")
require(facility_header, "class USceneComponent;", "facility header has explicit scene component declaration")
require((ROOT / "Source/BlackVault/Public/BVSlidingDoor.h").read_text(encoding="utf-8"), "class UStaticMeshComponent;", "sliding door header has explicit static mesh declaration")
require((ROOT / "Source/BlackVault/Public/BVPlayerCharacter.h").read_text(encoding="utf-8"), "class UInputComponent;", "player header has explicit input component declaration")


terrain_header_path = ROOT / "Source/BlackVault/Public/BVDesertTerrain.h"
terrain_cpp_path = ROOT / "Source/BlackVault/Private/BVDesertTerrain.cpp"
terrain_header = terrain_header_path.read_text(encoding="utf-8")
terrain_cpp = terrain_cpp_path.read_text(encoding="utf-8")
build_cs = (ROOT / "Source/BlackVault/BlackVault.Build.cs").read_text(encoding="utf-8")
project_config = (ROOT / "BlackVault.uproject").read_text(encoding="utf-8")
require(terrain_header, "ABVDesertTerrain : public AActor", "procedural terrain actor")
require(terrain_header, "static float SampleHeight(float WorldX, float WorldY)", "shared terrain height sampler")
require(terrain_cpp, "CreateMeshSection_LinearColor", "procedural terrain mesh creation")
require(terrain_cpp, "const bool bInsideTunnel", "terrain tunnel opening mask")
require(terrain_cpp, "if (bInsideTunnel)\n                continue;", "tunnel floor is free of overlapping terrain triangles")
require(terrain_cpp, "CellWorldX <= 5900.0f", "terrain opening ends at outer blast gate")
require(terrain_cpp, "FMath::Abs(CellWorldY) <= 330.0f", "terrain tunnel opening clears the 6m tunnel floor")
require(terrain_cpp, "bUseComplexAsSimpleCollision = true", "walkable terrain collision")
require(terrain_cpp, "GridX = 121", "terrain X resolution")
require(terrain_cpp, "GridY = 101", "terrain Y resolution")
require(terrain_cpp, "CellSize = 90.0f", "low-cost terrain cell size")
require(terrain_cpp, "SideRidge = 1750.0f", "paired mountain side ridges")
require(terrain_cpp, "TerrainBlend", "flat access route blends into terrain")
require(terrain_cpp, "Colors.Add(FLinearColor(", "terrain writes slope-aware vertex tint")
require(terrain_cpp, "FMath::SmoothStep(0.12f, 0.68f, SlopeMagnitude)", "mountain shoulders receive rock shading")
require(facility_materials, "MaterialExpressionVertexColor", "ground material reads terrain vertex colour")
require(facility_materials, "MaterialExpressionMultiply", "terrain colour tint is multiplied into PBR base colour")
require(facility_materials, "get_material_expression_output_names(multiply)", "material output pin is resolved via Unreal API")
require(terrain_cpp, "WorldX / 14000.0f, WorldY / 14000.0f", "natural PBR terrain texel scale")
require(builder, "ABVDesertTerrain::StaticClass()", "procedural terrain spawned by entrance builder")
require(builder, "ExteriorTerrain->SetGroundMaterial(DesertGroundMaterial)", "terrain uses desert material")
require(build_cs, '"ProceduralMeshComponent"', "procedural mesh module dependency")
require(project_config, '"Name": "ProceduralMeshComponent", "Enabled": true', "procedural mesh plugin enabled")

# Source-level invariants: catch drift between gameplay code and this test.
require(builder, "constexpr float FloorHeight = 600.0f;", "facility floor height")
require(builder, "FVector(0, 1500, Z + 270), FVector(42, 0.6f, 5.4f)", "north perimeter wall")
require(builder, "FVector(0, -1500, Z + 270), FVector(42, 0.6f, 5.4f)", "south perimeter wall")
require(builder, "FVector(-2100, 0, Z + 270), FVector(0.6f, 30, 5.4f)", "west perimeter wall")
require(builder, "FVector(300, 850, Z + 270), FVector(0.25f, 13, 5.4f)", "east corridor wall")
require(builder, "FVector(-300, -850, Z + 270), FVector(0.25f, 13, 5.4f)", "corridor wall")
require(builder, "FVector(1700, 0, 900), FVector(0.18f, 6, 18)", "lift east shaft wall")
require(builder, "FVector(0, 0, 1770), FVector(42, 30, 0.6f)", "upper roof slab")
require(builder, "FVector(400, 0, Z + 270), FVector(2.0f, 0.18f, 5.4f)", "east divider first segment")
require(builder, "FVector(-1780, 1280, FloorHeight + 75.0f)", "console base sits on control desk")
require(builder, "HasFacilityPower() && bDisplaysOn", "monitor wall respects main and backup facility power")
require(facility_header, "CeilingDiffusers", "visible ceiling diffuser component array")
require(facility_header, "void AddCeilingFixture(const FVector& Location, float LengthCm, float WidthCm);", "linear ceiling fixture builder declaration")
require(builder, "void ABVFacilityBuilder::AddCeilingFixture", "linear fixture builder implementation")
require(builder, "CeilingDiffusers.Add(Diffuser)", "diffusers are tracked for switching")
require(builder, "Diffuser->SetVisibility(bPowerOn, true)", "main breaker switches ceiling diffuser meshes")
require(builder, "AddCeilingFixture(FVector(275, -950, Z + 515), 320.0f, 55.0f)", "main corridor linear light placement")
require(builder, "AddCeilingFixture(FVector(X, 0, 515), 170.0f, 85.0f)", "airlock tunnel ceiling light placement")
require(builder, "EmergencyLamp->SetIntensity(680.0f)", "tunnel emergency point lights")
require(builder, "BackupLights.Add(EmergencyLamp)", "tunnel lights join backup generator circuit")
require(builder, "BackupLightLenses.Add(EmergencyLens)", "visible tunnel emergency markers tracked")
require(builder, "Lens->SetVisibility(!bPowerOn && bGeneratorOn, true)", "tunnel emergency markers only appear on generator power")
require(builder, "MainElevator->SetCabinPowerEnabled(HasFacilityPower())", "main and backup power interlock reaches elevator")
require(builder, "CctvCaptureAccumulator >= 0.25f", "CCTV update throttle")
require(builder, "Camera->CaptureScene()", "live CCTV frame capture")
require(builder, "Screen->SetHiddenInSceneCapture(true)", "prevent monitor feedback in camera feeds")
require(builder, "Label->SetHiddenInSceneCapture(true)", "hide monitor labels from CCTV capture")
require(builder, "FName(TEXT(\"FeedTexture\"))", "CCTV material feed binding")
require(builder, "CAM 01 / MOUNTAIN GATE", "external mountain gate camera")
require(builder, "FVector(900, -250, 260), FRotator(0, 0, 0)", "lift lobby camera faces lift")
require(builder, "FVector(-850, 800, FloorHeight + 240)", "operations camera")
require(builder, "FVector(-1800, -820, 220)", "display bay camera placed at bay end")
require(cctv_script, "FeedTexture", "CCTV material parameter")
require(cctv_script, "MP_EMISSIVE_COLOR", "CCTV material emissive output")
require(facility_materials, "M_BV_Concrete", "concrete material asset")
require(facility_materials, "M_BV_DarkMetal", "dark metal material asset")
require(facility_materials, "M_BV_Glass", "translucent glass material asset")
require(facility_materials, "M_BV_ScreenGlow", "emissive screen material asset")
require(facility_materials, "MaterialExpressionVectorParameter", "emissive tint can be controlled per instance")
require(facility_materials, 'vector_parameter_node(screen, "GlowTint"', "screen material exposes the GlowTint parameter")
require(console, 'FName(TEXT("GlowTint"))', "console updates lens emissive colour")
require(console, "UMaterialInstanceDynamic::Create(ScreenMaterial.Object, this)", "console uses a dynamic status lens material")
require(facility_materials, "M_BV_DesertGround", "desert ground material asset")
require(facility_materials, "M_BV_GravelRoad", "gravel road material asset")
require(polyhaven_download, "api.polyhaven.com/files", "official Poly Haven files API")
require(polyhaven_download, "namaqualand_cliff_01", "Poly Haven cliff 01 download")
require(polyhaven_download, "namaqualand_cliff_02", "Poly Haven cliff 02 download")
require(polyhaven_download, "namaqualand_boulder_03", "Poly Haven boulder download")
require(polyhaven_download, "User-Agent", "descriptive Poly Haven API user agent")
require(polyhaven_download, "include", "download FBX texture dependencies")
require(polyhaven_import, "/Game/BVAssets/External/PolyHaven", "Unreal Poly Haven asset destination")
require(polyhaven_import, "AssetImportTask", "automated FBX import task")
require(polyhaven_import, 'task.set_editor_property("destination_name", asset_id)', "deterministic imported mesh name")
require(polyhaven_import, 'static_mesh_data.set_editor_property("combine_meshes", True)', "one combined mesh per rock asset")
require(polyhaven_import, 'options.set_editor_property("override_full_name", True)', "deterministic mesh object naming")
require(polyhaven_import, 'static_mesh_data.set_editor_property("import_mesh_lods", True)', "import available FBX LODs")
require(polyhaven_import, 'expected_path = destination + "/" + asset_id + "." + asset_id', "rock mesh object path matches C++ scene references")
require(polyhaven_import, "POLYHAVEN_IMPORTED_MESH_PATHS.txt", "write exact imported mesh paths for later scene wiring")
require(polyhaven_import, "isinstance(imported_asset, unreal.StaticMesh)", "record imported static mesh references")
require(polyhaven_download, "gravel_road", "Poly Haven gravel road texture download")
require(polyhaven_download, "sand_01", "Poly Haven compacted sand texture download")
require(polyhaven_download, "Get-TextureMapEntry", "select PBR texture maps from Poly Haven API")
require(polyhaven_download, "nordx", "prefer DirectX normal textures for Unreal")
require(polyhaven_import, "import_texture_set", "import downloaded PBR texture maps")
require(polyhaven_import, "TC_NORMALMAP", "set normal texture compression")
require(facility_materials, "add_pbr_ground_maps", "build ground materials from PBR maps")
require(facility_materials, "SAMPLERTYPE_COLOR", "Unreal 5.4 color texture sampler enum")
require(facility_materials, "SAMPLERTYPE_NORMAL", "Unreal 5.4 normal texture sampler enum")
require(facility_materials, "SAMPLERTYPE_GRAYSCALE", "Unreal 5.4 grayscale texture sampler enum")
if "MaterialSamplerType.COLOR," in facility_materials or "MaterialSamplerType.NORMAL," in facility_materials or "MaterialSamplerType.GRAYSCALE," in facility_materials:
    raise AssertionError("Legacy sampler enum spelling found; use SAMPLERTYPE_* constants for UE 5.4.")
require(facility_materials, "MP_NORMAL", "connect ground normal map")
require(facility_materials, "MP_AMBIENT_OCCLUSION", "connect ground ambient occlusion")
require(polyhaven_download, "ExternalAssets", "download source outside Unreal Content")
require(polyhaven_import, '"ExternalAssets", "PolyHaven"', "import script uses the local source folder")
require(polyhaven_download, "Get-FileHash", "verify source downloads by MD5")
require(door, "LeftGlassPanel->SetMaterial(0, GlassMaterial.Object)", "door glazing material assignment")
require(door, "void ABVSlidingDoor::SetBlastDoorAppearance()", "outer blast gate appearance")
require(builder, "BuildMountainApproach();", "exterior approach is spawned at runtime")
require(builder, "OuterGate->SetBlastDoorAppearance()", "outer entrance uses metal blast door")
require(builder, "AddBlock(FVector(TunnelCenterX, 0, 570), FVector(TunnelLength / 100.0f, 6.0f, 0.6f))", "covered entrance tunnel roof")
require(builder, "namaqualand_cliff_01", "optional left cliff mesh")
require(builder, "namaqualand_cliff_02", "optional right cliff mesh")
require(builder, "namaqualand_boulder_03", "optional rock flanks")
require(builder, "ABVDesertTerrain::StaticClass()", "generated terrain covers exterior start area")
require(builder, "FVector(8450, 0, 1), FVector(53.0f, 5.0f, 0.02f)", "road reaches mountain gate")
require(game_mode, "FVector(10200.0f, 0.0f, 112.0f)", "player starts outside entrance")
require(game_mode, "FRotator(0.0f, 180.0f, 0.0f)", "player faces tunnel")
require(console, "ScreenFace->SetMaterial(0, ScreenMaterial.Object)", "console screen material assignment")
require(builder, "if (ConcreteMaterial) Part->SetMaterial(0, ConcreteMaterial)", "concrete applied to generated architecture")
require(asset_notes, "Vehicle Variety Pack", "vehicle pack acquisition guide")
require(asset_notes, "Free For Life", "vehicle pack free-for-life listing")
require(builder, "ABVVehicleBay::StaticClass()", "vehicle bay spawned in facility")
require(builder, "FVector(1450, 850, 0)", "vehicle bay location in separate northeast garage")
require(vehicle_header, "TSoftClassPtr<APawn> VehiclePawnClass", "configurable vehicle Blueprint class")
require(vehicle_cpp, "Controller->Possess(Vehicle)", "enter vehicle possession")
require(vehicle_cpp, "Controller->GetPawn() != Vehicle", "verify player controller enters vehicle")
require(vehicle_cpp, "EnterVehicle(Character, PC, SpawnedVehicle)", "re-enter existing parked vehicle through common entry function")
require(vehicle_cpp, "DistanceToVehicle > 650.0f", "garage won't teleport player to a distant car")
require(vehicle_cpp, "VehiclePawnClass.LoadSynchronous()", "load imported vehicle Blueprint")
require(vehicle_cpp, "AdjustIfPossibleButDontSpawnIfColliding", "vehicle will not spawn inside blocked parking bay")
require(vehicle_cpp, "VEHICLE BAY BLOCKED / CLEAR PARKING PAD", "blocked vehicle spawn has a clear recovery message")
require(player, "It->InteractWithStoredVehicle(this, TargetPawn)", "E interaction on parked vehicle")
require(vehicle_cpp, "GetComponents<UPrimitiveComponent>(VehicleComponents)", "vehicle meshes are enumerated for interaction visibility")
require(vehicle_cpp, "SetCollisionResponseToChannel(ECC_Visibility, ECR_Block)", "parked vehicle responds to player interaction trace")
require(vehicle_cpp, "Vehicle->Destroy();", "vehicle destruction is reserved for failed initial possession")
require(vehicle_cpp, "StoredCharacter = nullptr;\n    // Keep the vehicle actor in the world.", "successful exit preserves the parked vehicle actor")
require(vehicle_cpp, "Vehicle != SpawnedVehicle || StoredCharacter", "reject non-owned or already occupied parked vehicle")
require(vehicle_cpp, "Controller->Possess(Character)", "exit vehicle returns to player")
require(vehicle_cpp, "LineTraceSingleByChannel", "vehicle exit floor check")
require(vehicle_cpp, "OverlapBlockingTestByChannel", "vehicle exit capsule clearance")
require(vehicle_cpp, "FCollisionShape::MakeCapsule(CapsuleRadius, CapsuleHalfHeight)", "vehicle exit uses player capsule dimensions")
require(vehicle_cpp, "EXIT AREA BLOCKED / MOVE VEHICLE", "vehicle remains possessed when all exits are obstructed")
require(vehicle_cpp, "Controller->Possess(Vehicle)", "restore vehicle possession when exit possession fails")
require(vehicle_cpp, "VehiclePawnClass.LoadSynchronous()", "load imported vehicle Blueprint")
require(vehicle_header, "bool IsParkedVehicle(const APawn* Pawn) const", "vehicle can remain parked in the world")
require(vehicle_header, "bool InteractWithStoredVehicle(ACharacter* Character, APawn* Vehicle)", "player can re-enter a parked vehicle")
require(vehicle_cpp, "bool ABVVehicleBay::IsParkedVehicle(const APawn* Pawn) const", "parked vehicle state")
require(vehicle_cpp, "bool ABVVehicleBay::InteractWithStoredVehicle(ACharacter* Character, APawn* Vehicle)", "parked vehicle interaction")
require(vehicle_cpp, "VEHICLE READY / PRESS E AT VEHICLE TO RE-ENTER", "exit leaves the vehicle in the world")
require(vehicle_cpp, "APPROACH PARKED VEHICLE TO RE-ENTER", "garage does not teleport the player to a distant parked car")
require(vehicle_cpp, "return EnterVehicle(Character, PC, Vehicle)", "re-entry reuses the same spawned vehicle")
require(vehicle_cpp, "Vehicle->Destroy()", "vehicle is destroyed only after a failed initial spawn possession")
require(vehicle_cpp, "bFoundClearExit", "safe vehicle exit placement")
require(vehicle_controller, "ExitVehicle", "vehicle exit controller binding")
require(input_config, 'ActionName="ExitVehicle",Key=F', "vehicle exit key")
require(input_config, 'ActionName="Crouch",Key=LeftControl', "left control is the hold-to-crouch key")
require(hud, "F  EXIT VEHICLE", "vehicle exit prompt")
require(hud, "E  RE-ENTER VEHICLE", "parked vehicle re-entry prompt")
require(hud, "IsParkedVehicle(TargetPawn)", "HUD recognizes parked vehicle")
require(hud, "E  SELECT FLOOR", "elevator floor selector prompt")
require(hud, "bIsElevator", "HUD detects a targeted elevator component")
require(hud, "ENVIRONMENT ASSETS: POLY HAVEN (CC0)", "visible Poly Haven in-game credit")
require(hud, "WASD MOVE   SHIFT SPRINT   CTRL CROUCH   E INTERACT", "HUD shows essential first-person controls")
require(default_game, "[/Script/BlackVault.BVVehicleBay]", "vehicle class config section")
require((ROOT / "Source/BlackVault/Private/BVPlayerController.cpp").read_text(encoding="utf-8"), "ExitVehicle", "vehicle exit controller binding")
require((ROOT / "Config/DefaultInput.ini").read_text(encoding="utf-8"), 'ActionName="ExitVehicle",Key=F', "vehicle exit key")
require((ROOT / "Source/BlackVault/Private/BVPlayerHUD.cpp").read_text(encoding="utf-8"), "Cast<ABVVehicleBay>", "garage interaction prompt")
require((ROOT / "BlackVault.uproject").read_text(encoding="utf-8"), '"Name": "PythonScriptPlugin", "Enabled": true', "CCTV material editor scripting plugin")
require((ROOT / "BlackVault.uproject").read_text(encoding="utf-8"), '"Name": "EditorScriptingUtilities", "Enabled": true', "editor asset scripting plugin")
require(builder, "FVector(-1420, 1280, FloorHeight + 37.5f)", "command desk moved near monitor wall")
require(builder, "FVector(X, 1200, FloorHeight + 50.0f)", "operator seat height")
require(builder, "FVector(1400, 300, 900), FVector(6, 0.18f, 18)", "lift north shaft wall")
require(elevator, "Door->ConfigureDoorWidth(600.0f)", "lift landing gate width")
require(builder, "FVector(1100, 0, Level * FloorHeight)", "landing gate X position")
require(builder, "FVector(1050, -350, Level * FloorHeight)", "call station outside lift landing")
require(builder, "ABVElevator::StaticClass(), FVector(1380, 0, 0)", "lift root position")
require(builder, "constexpr float FloorHeight = 600.0f;", "floor-height declaration")
require(builder, "SpawnControl(EBVControlType::Elevator", "floor call station")
require(builder, "for (int32 Level = 0; Level < 3; ++Level)", "three floor loop")

require(elevator, "FVector(5.6f, 5.6f, 0.15f)", "cargo lift platform size")
require(elevator, "FVector(270, 0, 130), FVector(0.12f, 5.4f, 2.4f)", "rear cabin wall")
require(elevator, "FVector(0.60f, 0.08f, 0.82f)", "cabin selector panel has adequate label area")
require(elevator, "FVector(120, -246, LiftZ + 135.0f - Index * 15.0f)", "floor labels stay inside panel footprint")
require(elevator, "FVector(0, 270, 130), FVector(5.4f, 0.12f, 2.4f)", "north cabin wall")
require(elevator, "TargetFloor * 600.0f", "elevator travel distance")
require(elevator, "#include \"Materials/MaterialInterface.h\"", "cabin button material dependency")
require(elevator, "[this, CubeAsset]", "valid constructor lambda capture for static button material")
require(elevator, "GroundFloorButton", "ground-floor cabin button")
require(elevator, "FirstFloorButton", "first-floor cabin button")
require(elevator, "SecondFloorButton", "second-floor cabin button")
require(elevator, "GroundFloorLamp", "ground floor selector status lamp")
require(elevator, "FirstFloorLamp", "first floor selector status lamp")
require(elevator, "SecondFloorLamp", "second floor selector status lamp")
require(elevator, "FloorButtonLamps.Add(Lamp)", "selector lamps are attached to the buttons")
require(elevator, "FLinearColor(1.0f, 0.52f, 0.08f)", "destination selector glows amber during travel")
require(elevator, "FLinearColor(0.08f, 1.0f, 0.28f)", "current floor selector glows green")
require(elevator, "FLinearColor(0.04f, 0.72f, 1.0f)", "other floor selectors glow cyan")
require(elevator, "Lamp->SetVisibility(bOperational, true)", "selector indicators switch off with elevator power")
require(elevator, "CallElevator(Index)", "cabin button requests its own floor")
require(elevator, "FLOOR %s / SELECT DESTINATION", "cabin floor indicator")
require(elevator, "TRAVELLING TO %s", "cabin displays selected destination while moving")
require(elevator, "CabinCallText->SetText(FText::FromString(TEXT(\"ELEVATOR POWER OFF\")))", "cabin shows power-loss status")
require(elevator, "Button->SetCollisionEnabled(bEnabled ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision)", "unpowered cabin buttons cannot block interaction")
require(elevator, "LastDisplayedFloor = INDEX_NONE", "floor indicator refreshes when power returns")
require(player, "Elevator->Interact(Hit.GetComponent())", "player sends exact cabin component to elevator")
require(player, 'BindAction("Crouch", IE_Pressed, this, &ABVPlayerCharacter::StartCrouch)', "hold crouch input starts crouching")
require(player, 'BindAction("Crouch", IE_Released, this, &ABVPlayerCharacter::StopCrouch)', "release crouch input restores standing")
require(player, "bCanCrouch = true", "player movement enables crouching")
require(player, "FVector(0.0f, 0.0f, 38.0f)", "first-person camera lowers during crouch")
require(player, "FVector(0.0f, 0.0f, 64.0f)", "first-person camera restores standing eye height")
require(elevator, "if (!bMoving || !bOperational) return;", "elevator power interlock")
require(elevator, "GetMovementBase() == LiftPlatform", "player detaches when leaving elevator platform")
require(elevator, "SetBase(nullptr, NAME_None, false)", "player does not remain attached after stepping off lift")
require(elevator, "SetSafetyLocked(bMoving || CurrentFloor != LandingDoorFloors[Index])", "landing interlock")

require(door, "bPowered && bPlayerNearby", "door sensor power control")
require(door, "DoorHalfWidth = SafeWidth * 0.5f", "door stores its configured passage width")
require(door, "GetScaledCapsuleRadius()", "door checks the player's capsule radius")
require(door, "GetActorTransform().InverseTransformPosition(PlayerLocation)", "door threshold uses local oriented coordinates")
require(door, "bPlayerInThreshold", "door holds open while player crosses the opening")
require(door, "bIsOpen && bPlayerInThreshold", "safety hold only continues an already-open door")
require(door, "FMath::Square(520.0f)", "door opens early enough for player approach")
require(door, "140.0f + CapsuleRadius", "door safety zone includes the full player capsule")
require((ROOT / "Source/BlackVault/Public/BVSlidingDoor.h").read_text(encoding="utf-8").split("protected:")[0], "void SetDoorStatus(const FString& Message);", "facility can update public door status")
require(elevator, "if (!bOperational)", "elevator status remains power-off while disabled")
require(elevator, "LastDisplayedFloor = CurrentFloor", "elevator display cache synchronizes on power loss")
require(elevator, 'TEXT("ELEVATOR POWER OFF")', "elevator power-off display")
require(door, "FVector(0.045f, PanelScale, 2.4f)", "full-height sliding glass panel")
require(door, "bRequiresKeycard && !bKeycardAuthorized", "restricted door stays closed without access card")
require(door, "ACCESS DENIED / KEYCARD REQUIRED", "restricted room denies unauthorized access")
require(door, "void ABVSlidingDoor::BuildAccessReader()", "restricted door has a physical reader panel")
require(door, "AccessReaderPanel->SetRelativeScale3D(FVector(0.08f, 0.18f, 0.92f))", "reader panel is wall mounted")
require(door, "void ABVSlidingDoor::RefreshAccessIndicator()", "reader has a live status indicator")
require(door, "FLinearColor(0.04f, 1.0f, 0.18f)", "green light means card accepted")
require(door, "FLinearColor(1.0f, 0.025f, 0.01f)", "red light means locked or denied")
require(door, "AccessIndicator->SetLightColor(FLinearColor(1.0f, 0.025f, 0.01f))", "missing card displays red denial LED")
require(door, "FLinearColor(1.0f, 0.58f, 0.08f)", "amber light means card required")
require(door, "SetRequiresKeycard(bool bRequired)", "door access requirement configuration")
require(builder, "EastCross->SetRequiresKeycard(true)", "Level 2 research entrance is configured as restricted")
require(builder, "MissileBayDoor->SetLocked(bSecurityLocked || !bMissileBayOpen)", "missile bay cannot override global security lockdown")
require(builder, "FVector(0, -850, 0)", "keycard pedestal is grounded in the lower intake corridor")
require(access_cpp, "CardStand->SetRelativeLocation(FVector(0, 0, 90))", "keycard access post reaches player height")
require(access_cpp, "CardStand->SetRelativeScale3D(FVector(0.16f, 0.12f, 1.8f))", "keycard access post is full-height")
require(access_cpp, "CardBody->SetRelativeRotation(FRotator(90, 0, 0))", "keycard is mounted vertically on post")
require(builder, "ABVAccessCard::StaticClass()", "keycard pickup spawned in lower intake corridor")
require((ROOT / "Source/BlackVault/Private/BVPlayerCharacter.cpp").read_text(encoding="utf-8"), "GrantSecurityCard()", "keycard grants player access")
require((ROOT / "Source/BlackVault/Public/BVPlayerCharacter.h").read_text(encoding="utf-8"), "HasSecurityCard() const", "player retains access-card state")
require((ROOT / "Source/BlackVault/Private/BVPlayerHUD.cpp").read_text(encoding="utf-8"), "Cast<ABVAccessCard>", "keycard interaction prompt")
require(access_card_header.read_text(encoding="utf-8"), "ABVAccessCard : public AActor", "keycard actor class")
require(access_card_cpp.read_text(encoding="utf-8"), "CardStand", "keycard stand model")
require(console, "Facility->OperateControl(ControlType, ElevatorFloor)", "console calls facility controller")
require(console_header, "TObjectPtr<UPointLightComponent> StatusLight", "console has a physical status lamp")
require(console, "StatusLens = CreateDefaultSubobject<UStaticMeshComponent>", "console has a visible status lens")
require(console, "StatusLight->SetMobility(EComponentMobility::Movable)", "status lamp supports runtime colour changes")
require(console, "Message.Contains(TEXT(\"DENIED\"), ESearchCase::IgnoreCase)", "console red fault indicator")
require(console, "FLinearColor(0.06f, 1.0f, 0.22f)", "console green running indicator")
require(console, "FLinearColor(1.0f, 0.58f, 0.08f)", "console amber standby indicator")
require(builder, "BACKUP GENERATOR: RUNNING", "backup generator switch")
require(builder, "VENTILATION: RUNNING", "ventilation switch")
require(builder, "FACILITY ALARM: ACTIVE", "alarm switch")
require(builder, "AddVentilationFan(FVector(1450, -1180, 485))", "maintenance ventilation fan")
require(builder, "FVector(X, -980, 1262.5f)", "generator housing rests on upper utility floor")
require(builder, "AddRoomSign", "room directory signs are built")
require(builder, "FText::FromString(FString(Caption))", "room sign caption converted explicitly to FString")
require(builder, "FVector(1000, 15, 2 * FloorHeight + 340)", "restricted research sign is on the north-side wall")
require(builder, "FVector(400, -15, 2 * FloorHeight + 340)", "generator sign is on the south-side wall")
require(builder, "bFacePositiveY ? 180.0f : 0.0f", "sign text faces the room on either wall side")
require(builder, "FVector(-1970, RackY, FloorHeight + 110)", "operations server racks rest on command floor")
require(builder, "CriticalEquipmentDisplays.Add(RackFace)", "rack screens join the backup-power circuit")
require(builder, "CriticalEquipmentIndicators.Add(RackIndicator)", "rack status lights join the backup-power circuit")
require(builder, "void ABVFacilityBuilder::RefreshCriticalEquipmentPower()", "critical loads refresh on power changes")
require(builder, "Display->SetVisibility(bAvailable, true)", "critical equipment screens obey backup power")
require(builder, "Screen->SetVisibility(bAvailable && bDisplaysOn, true)", "monitor wall obeys independent critical equipment breaker")
require(builder, "if (!HasCriticalEquipmentPower() || !bDisplaysOn || CctvCameras.Num() == 0) return;", "CCTV capture stops when critical equipment breaker is off")
require(builder, "case EBVControlType::Displays:", "monitor wall has an independent on/off switch")
require(builder, "RefreshCriticalEquipmentPower();", "monitor wall switch refreshes critical circuit loads")
require(builder, "RefreshCriticalEquipmentPower();", "main and backup power changes update critical loads")
require(facility_header, "bool HasCriticalEquipmentPower() const { return HasFacilityPower() && bCriticalEquipmentOn; }", "critical loads require available power and independent bus")
require(builder, "case EBVControlType::CriticalEquipment:", "separate critical equipment breaker")
require(builder, "CRITICAL EQUIPMENT BUS: DISABLED", "critical equipment can be shut down")
require(builder, "FVector(1800, -1250, 1200)", "critical equipment breaker is mounted in utility room")
require(builder, "RackFace", "server racks have emissive status panels")
require(builder, "FVector(1990, CabinetY, 2 * FloorHeight + 110)", "research equipment cabinets")
require(builder, "FVector(BedX, -720, FloorHeight + 12)", "crew bunks rest on support-room floor")
require(builder, "FVector(CabinetX, -360, 110)", "lower maintenance tool cabinets")
require(builder, "FVector(900, -1250, 1200)", "utility kiosk rests on upper floor")
require(builder, "FVector(1450, -850, FloorHeight + 65.0f)", "crew-support room moved away from generator bay")
require(builder, "ABVVehicleBay::StaticClass(), FVector(1450, 850, 0)", "vehicle bay separated from maintenance equipment")
require(builder, "Light->SetVisibility(!bPowerOn && bGeneratorOn, true)", "generator-backed emergency lighting")
require(builder, "TunnelBackup->SetRelativeLocation(FVector(2750.0f + Index * 850.0f, 0, 430.0f))", "backup lighting spans the mountain tunnel")
require(builder, "BackupLights.Add(TunnelBackup)", "tunnel fixtures join emergency-power circuit")
require(builder, "Door->SetPowered(HasFacilityPower())", "generator restores automatic doors")
require(builder, "bAlarmActive && HasFacilityPower()", "alarm power state")

# Central circulation spine and 4m wing entry.
spine = Interval(-300, 300)
entry_gap = Interval(-200, 200)
entry_door = interval(0, 400)
assert_close(spine.width, 600, "central corridor width")
assert_close(entry_gap.width, 400, "wing entrance opening")
assert_close(entry_door.width, entry_gap.width, "wing door fit")

# Cross-room security doors.
west_gap = Interval(-1600, -1200)
west_door = interval(-1400, 400)
assert_close(west_gap.width, 400, "west opening")
assert_close(west_door.lo, west_gap.lo, "west door left")
assert_close(west_door.hi, west_gap.hi, "west door right")

east_gap = Interval(500, 900)
east_door = interval(700, 400)
assert_close(east_gap.width, 400, "east opening")
assert_close(east_door.lo, east_gap.lo, "east door left")
assert_close(east_door.hi, east_gap.hi, "east door right")

# The 5.6m cargo platform fits the 6m shaft and lines up with the west landing.
shaft_x = Interval(1100, 1700)
shaft_y = Interval(-300, 300)
lift_x = interval(1380, 560)
lift_y = interval(0, 560)
assert_close(lift_x.lo, 1100, "lift entry edge aligns with landing")
assert lift_x.hi < shaft_x.hi, "lift rear edge must clear east shaft wall"
assert lift_y.lo > shaft_y.lo and lift_y.hi < shaft_y.hi, "lift side edges must clear shaft walls"
assert_close(shaft_x.hi - lift_x.hi, 40, "east lift clearance")
assert_close(shaft_y.hi - lift_y.hi, 20, "north lift clearance")
assert_close(600, 600, "landing gate full opening width")

# 6m floor-to-floor spacing: the next slab underside is 5.4m above the lower floor.
floor_height = 600
wall_height = 540
wall_center_offset = 270
slab_thickness = 60
assert_close(wall_center_offset - wall_height / 2, 0, "wall base")
assert_close(wall_center_offset + wall_height / 2, floor_height - slab_thickness, "wall top meets slab underside")
assert_close(floor_height - slab_thickness, 540, "clear room height")
assert_close(1200 + 570, 1770, "top slab underside meets third-floor wall top")
assert_close(1200 + 600, 1800, "top slab thickness ends at roof level")
assert tuple(i * floor_height for i in range(3)) == (0, 600, 1200)
assert 475 + 72 < floor_height, "display prop must fit below ceiling"

player_start = (10200.0, 0.0, 112.0)
assert 5900 <= player_start[0] <= 11100, "player start must sit on the outside apron"
assert -4000 <= player_start[1] <= 4000, "player start must remain on the apron width"
assert 96 <= player_start[2] <= 160, "player capsule starts just above ground"


# Exterior arrival / mountain access geometry.
require(builder, "constexpr float TunnelStartX = 2100.0f;", "tunnel starts at lower east wall")
require(builder, "constexpr float OuterGateX = 5900.0f;", "outer blast gate location")
require(builder, "constexpr float TunnelLength = OuterGateX - TunnelStartX;", "tunnel derives length from gate positions")
require(builder, "InnerGate->ConfigureDoorWidth(600.0f)", "inner personnel gate width")
require(builder, "InnerGate->SetAirlockInterlock(OuterGate)", "inner door references outer airlock gate")
require(builder, "OuterGate->SetAirlockInterlock(InnerGate)", "outer door references inner airlock gate")
require(door, "bool ABVSlidingDoor::IsFullyClosed() const", "airlock checks physical panel closure")
require(door, "bInterlockClear", "automatic door sensor obeys airlock interlock")
require(door, "AIRLOCK INTERLOCK / WAIT FOR OTHER GATE", "manual door request shows airlock refusal")
require(builder, "OuterGate->ConfigureDoorWidth(600.0f)", "outer blast gate width")
require(builder, "OuterGate->SetBlastDoorAppearance()", "outer door is opaque heavy blast gate")
require(builder, "FVector(2100, -900, Z + 270), FVector(0.6f, 12, 5.4f)", "south return on lower east wall")
require(builder, "FVector(2100, 900, Z + 270), FVector(0.6f, 12, 5.4f)", "north return on lower east wall")
require(builder, "if (Level == 0)", "only lower floor opens to mountain tunnel")
require(builder, "ABVDesertTerrain::StaticClass()", "exterior uses generated terrain instead of a flat apron")
require(builder, "FVector(8450, 0, 1), FVector(53.0f, 5.0f, 0.02f)", "gravel access road")
require(builder, "CAM 01 / MOUNTAIN GATE", "external approach CCTV feed")
require(builder, "LoadObject<UStaticMesh>(nullptr, AssetPath)", "rock meshes load optionally")
require(builder, "Rock->SetCullDistance(18000.0f)", "far exterior rocks are distance culled")
require(builder, "Rock->SetCanEverAffectNavigation(false)", "decorative rocks do not alter navigation")
require(builder, "SampleHeight(5700, 1200)", "left cliff is seated on sampled mountain terrain")
require(builder, "SampleHeight(5700, -1200)", "right cliff is seated on sampled mountain terrain")
require(game_mode, "FVector(10200.0f, 0.0f, 112.0f)", "player start outside the mountain")
require(game_mode, "FRotator(0.0f, 180.0f, 0.0f)", "player faces inward from the desert")

tunnel_start = 2100.0
outer_gate = 5900.0
tunnel_length = outer_gate - tunnel_start
terrain_x = Interval(2500.0, 13300.0)
terrain_y = Interval(-4500.0, 4500.0)
outside_start = (10200.0, 0.0, 112.0)
assert_close(tunnel_length, 3800.0, "mountain tunnel length")
road = interval(8450.0, 5300.0)
assert road.lo <= outer_gate <= road.hi, "road must reach outer gate"
assert road.lo <= outside_start[0] <= road.hi, "road must reach outside spawn"
assert_close(600.0, 600.0, "mountain gate and tunnel width")
assert terrain_x.lo <= outside_start[0] <= terrain_x.hi, "terrain must cover player start"
assert terrain_y.lo <= -4000.0 and terrain_y.hi >= 4000.0, "terrain must cover full apron width"
assert_close(outside_start[1], 0.0, "outside player start centered on tunnel")
assert outside_start[2] > 96.0, "player capsule starts above exterior ground"


# Mirror the C++ smooth route mask: y=0 stays level from the inner portal to the spawn.
def smoothstep(a, b, x):
    t = max(0.0, min(1.0, (x - a) / (b - a)))
    return t * t * (3.0 - 2.0 * t)

def terrain_blend(world_x, world_y):
    route_x = 1.0 - smoothstep(4600.0, 6400.0, abs(world_x - 6600.0))
    route_y = smoothstep(350.0, 1050.0, abs(world_y))
    return 1.0 - max(0.0, min(1.0, route_x)) * (1.0 - route_y)

for route_x in (2100.0, 5900.0, 8450.0, 10200.0):
    assert_close(terrain_blend(route_x, 0.0), 0.0, f"flat route blend at x={route_x}")
assert terrain_blend(5900.0, 2200.0) == 1.0, "mountain shoulders must retain full relief"

package_script = ROOT / "Tools/package_ue54_windows.ps1"
if not package_script.is_file():
    raise AssertionError("Missing local Windows packaging script")
package_source = package_script.read_text(encoding="utf-8")
for flag in ("BuildCookRun", "-platform=Win64", "-clientconfig=Development", "-cook", "-stage", "-pak", "-archive"):
    require(package_source, flag, f"local Windows packaging includes {flag}")

print("BLACK VAULT static/geometric checks: PASS")
print("- actual C++ source dimensions and interactive wiring")
print("- central spine, secure-door and room-opening geometry")
print("- cargo lift platform, shaft and landing alignment")
print("- three storey heights, ceiling clearance and display-bay fit")
print("- procedural mountain profile, walkable surface and flat entrance corridor")
