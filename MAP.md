# Map (from three campus photos)

![top view](map_preview.png)

- West corridor (photo 1): banded brick wall, classroom doors, two computer labs, extinguishers, pipes, railing over the void.
- Central hall (photo 2): round columns, chairs, red tile grid.
- East gallery (photo 3): block wall with windows and AC units, column row, cafe tables, and a networking lab.
- Added for gameplay: two computer labs behind the west wall, a networking lab in the east gallery, two partitions to hide behind, exit on the north wall.

How the three areas connect and all dimensions are estimates. Edit the numbers in Scripts/build_blockout.py and rerun.

## Run it
1. Open the project in Unreal Editor. The project enables the Python Editor Script Plugin.
2. Tools > Execute Python Script > `Scripts/run_cp01_blockout.py`. It creates or opens `L_Campus`, stages the replacement blockout, and saves the map and generated materials after the actors spawn.
3. Press P to inspect generated navigation. Hide the `CE_Blockout/Ceiling` folder while editing.

Rerunning replaces actors in `CE_Blockout`, so keep hand-placed actors outside that folder. If spawning fails, the previous `CE_Blockout` remains in place; rerunning clears the incomplete `CE_Blockout_Staging` folder first.
