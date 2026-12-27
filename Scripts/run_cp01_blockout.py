"""Create L_Campus, run the CP01 blockout, and save the generated assets.

Run in Unreal Editor with Python Editor Script Plugin enabled:
Tools > Execute Python Script > this file.
"""

import unreal
from pathlib import Path

LEVEL_PATH = "/Game/Levels/L_Campus"
BLOCKOUT_SCRIPT = Path(__file__).with_name("build_blockout.py")

if unreal.EditorAssetLibrary.does_asset_exist(LEVEL_PATH):
    unreal.EditorLevelLibrary.load_level(LEVEL_PATH)
else:
    unreal.EditorLevelLibrary.new_level(LEVEL_PATH)

with open(BLOCKOUT_SCRIPT, "r", encoding="utf-8") as source_file:
    source = source_file.read()
exec(compile(source, str(BLOCKOUT_SCRIPT), "exec"), {})

unreal.EditorLoadingAndSavingUtils.save_current_level()
unreal.EditorAssetLibrary.save_directory(
    "/Game/CyberEscape/Blockout", only_if_is_dirty=False, recursive=True
)
unreal.log("CP01 saved /Game/Levels/L_Campus")
