# Horror School - Classroom (Free) (Unreal Engine 5.8)

## Overview

One complete, furnished classroom of an abandoned American high school, taken from the Horror School Complete pack: walls with windows and the classroom door, vinyl floor, suspended ceiling with dim fluorescent lights, chalkboard, whiteboard, desks and chairs, lockers, shelves, safety equipment and small props. The teacher character and the corridor are not included (they are part of Horror School Complete). 44 ready asset Blueprints (`Blueprints/BP_RSG_*`); `Maps/L_RSG_HorrorSchool_Classroom_Demo` is the assembled, lit, playable classroom and `Maps/L_RSG_HorrorSchool_Classroom_Overview` shows every asset with a label. Names and paths match Horror School Complete (`/Game/HorrorSchool`) and the Unity edition.

## Technical Details

| Item | Value |
|---|---|
| Engine | Unreal Engine 5.8 (Lumen GI and reflections, virtual shadow maps; no baked lighting) |
| Distribution | Complete project |
| Unique meshes | 51 static meshes; no skeletal meshes |
| Triangles | 102,804 total; 2 (SM_RSG_CeilingTile) - 9,734 (SM_RSG_Backpack) per mesh |
| Vertices | 101,891 total |
| LODs / Nanite | No / No |
| Collision | complex-as-simple on every mesh; the opening leaf of the classroom door has simple collision |
| Materials | 2 master materials (opaque, translucent) + 46 material instances |
| Textures | 140 (4x4: 6, 1024x1024: 41, 1024x2048: 3, 2048x2048: 84, 4096x4096: 6); `_BC` base colour (sRGB, 45), `_N` normal (DirectX, 45), `_ORM` AO / roughness / metallic (45), `_E` emissive (5) |
| Blueprints | 56 (44 assets, 7 classroom door parts, demo: first-person player with a flashlight on F, HUD, GameMode, overview fly GameMode, flicker light) |
| Maps | 2: L_RSG_HorrorSchool_Classroom_Demo (373 actors, 6 movable local lights + a sky light), L_RSG_HorrorSchool_Classroom_Overview (startup map) |
| Scale | 1 unit = 1 cm |
| Plugins | none required |

## Included Content

```
HorrorSchool_Classroom_Free.uproject, Config/
Content/HorrorSchool/
  Blueprints/  BP_RSG_* assets; Parts/ classroom door pieces; Demo/ player, HUD, GameModes; Lighting/ flicker light
  Maps/        L_RSG_HorrorSchool_Classroom_Demo, L_RSG_HorrorSchool_Classroom_Overview
  Materials/   Masters/ M_RSG_Surface_*, Instances/ MI_RSG_*
  Meshes/      SM_RSG_*
  Textures/    T_RSG_*
  Documentation/  HorrorSchool_Classroom_Free_Documentation.md (this file; a text file, open it in a text editor)
```

## Setup Instructions

1. Extract the zip and open `HorrorSchool_Classroom_Free.uproject` with Unreal Engine 5.8; let the shaders compile.
2. The editor opens the overview map: press Play to fly around with WASD and the mouse (E / Q up and down).
3. Open `Maps/L_RSG_HorrorSchool_Classroom_Demo`, press Play and click the viewport to capture the mouse: WASD walk, mouse look, F flashlight on / off, Shift+F1 releases the mouse, Esc ends Play. The classroom door stays closed in the free demo (the corridor behind it is part of the Complete).
4. To use the assets elsewhere: Content Browser > `HorrorSchool` folder > Asset Actions > Migrate. The folder matches Horror School Complete, so the Complete can be added to the same project later.

## Notes

- Every placed asset is an instance of its Blueprint: edit the Blueprint to change all instances. The door leaf turns around its own pivot component.
- The flicker lights wait 3-10 s, dip for 0.07-0.14 s and restore; all lighting is realtime. The night look has no sky, sky atmosphere or fog on purpose (moonlight through the windows, dim fluorescent tubes).
- Some textbooks, boxes and papers in the demo are scaled or tilted as set dressing; the Blueprints themselves are at scale 1.
- Ceiling tiles are single-sided planes, seen from below.
- AI-generated content: the 3D models and their textures were created with an AI-assisted workflow (AI image and image-to-3D generation), then edited, textured and prepared by RetroStyleGames artists.
- FBX and loose PBR maps for DCC editing are delivered separately (HorrorSchool_Classroom_Free_FBX.zip).

## Support

RetroStyleGames - https://retrostylegames.com

## License

Standard Fab EULA.
