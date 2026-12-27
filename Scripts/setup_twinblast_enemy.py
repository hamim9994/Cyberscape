"""Retarget TwinBlast locomotion and assign the user's Enemy character.

Run after the CP05 C++ build in Unreal Editor:
Tools > Execute Python Script > Scripts/setup_twinblast_enemy.py
"""

import unreal

SOURCE_MESH_PATH = "/Game/Characters/UEFN_Mannequin/Meshes/SKM_UEFN_Mannequin"
TARGET_MESH_PATH = "/Game/Characters/Paragon/Heroes/TwinBlast/Meshes/SKM_TwinBlast_ActionHero"
RETARGETER_PATH = "/Game/Characters/Paragon/Heroes/TwinBlast/Rigs/RTG_UEFN_to_TwinBlast"
GAME_MODE_PATH = "/Game/Variant_Horror/Blueprints/BP_HorrorGameMode"
OUTPUT_PATH = "/Game/CyberEscape/EnemyAnimations"

SOURCE_ANIMATION_PATHS = (
    "/Game/Characters/UEFN_Mannequin/Animations/Idle/M_Neutral_Stand_Idle_Loop",
    "/Game/Characters/UEFN_Mannequin/Animations/Walk/M_Neutral_Walk_Loop_F",
    "/Game/Characters/UEFN_Mannequin/Animations/Run/M_Neutral_Run_Loop_F",
)

def require_asset(path):
    asset = unreal.load_asset(path)
    if not asset:
        raise RuntimeError("Missing asset: " + path)
    return asset

source_mesh = require_asset(SOURCE_MESH_PATH)
target_mesh = require_asset(TARGET_MESH_PATH)
retargeter = require_asset(RETARGETER_PATH)
source_animations = [require_asset(path) for path in SOURCE_ANIMATION_PATHS]

registry = unreal.AssetRegistryHelpers.get_asset_registry()
source_asset_data = []
for animation in source_animations:
    package_path = animation.get_path_name().rsplit(".", 1)[0]
    asset_data = registry.get_asset_by_object_path(unreal.SoftObjectPath(animation.get_path_name()))
    if not asset_data.is_valid():
        raise RuntimeError("Asset Registry could not resolve: " + package_path)
    source_asset_data.append(asset_data)

unreal.EditorAssetLibrary.make_directory(OUTPUT_PATH)
inputs = unreal.IKRetargetBatchOperationInputs()
inputs.assets_to_retarget = source_asset_data
inputs.source_mesh = source_mesh
inputs.target_mesh = target_mesh
inputs.ik_retarget_asset = retargeter
inputs.target_path = OUTPUT_PATH
inputs.prefix = "TB_"
inputs.b_use_source_path = False
inputs.b_include_referenced_assets = False
inputs.b_overwrite_existing_files = True

retargeted = unreal.IKRetargetBatchOperation.run_batch_retarget(inputs)
if len(retargeted) < 3:
    raise RuntimeError("TwinBlast retarget did not create all three locomotion clips.")

retargeted_by_name = {}
for asset_data in retargeted:
    asset = asset_data.get_asset()
    if asset:
        retargeted_by_name[str(asset_data.asset_name)] = asset

def find_retargeted(source_name):
    expected_name = "TB_" + source_name
    if expected_name in retargeted_by_name:
        return retargeted_by_name[expected_name]
    asset = unreal.load_asset(OUTPUT_PATH + "/" + expected_name)
    if not asset:
        raise RuntimeError("Could not load retargeted clip: " + expected_name)
    return asset

game_mode_blueprint = require_asset(GAME_MODE_PATH)
game_mode_cdo = game_mode_blueprint.generated_class.get_default_object()
game_mode_cdo.set_editor_property("enemy_skeletal_mesh", target_mesh)
game_mode_cdo.set_editor_property("enemy_idle_animation", find_retargeted("M_Neutral_Stand_Idle_Loop"))
game_mode_cdo.set_editor_property("enemy_walk_animation", find_retargeted("M_Neutral_Walk_Loop_F"))
game_mode_cdo.set_editor_property("enemy_run_animation", find_retargeted("M_Neutral_Run_Loop_F"))
unreal.EditorAssetLibrary.save_loaded_asset(game_mode_blueprint)

unreal.log("TwinBlast enemy mesh and retargeted idle/walk/run clips are assigned to BP_HorrorGameMode.")
