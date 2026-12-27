# CyberEscape

3D horror escape game for cybersecurity awareness. Unreal Engine 5.8, C++ and Blueprints, Windows.
CSE 4100, Varendra University.

## 1. Requirements
- Unreal Engine 5.8 (whole team on the same version)
- Visual Studio 2026 with "Desktop development with C++" and "Game development with C++"
- Git and Git LFS

## 2. Repository layout
| Path | Purpose |
|---|---|
| AGENTS.md | Rules every AI agent reads first |
| PROGRESS.md | Current checkpoint and session log |
| PLAN.md | Checkpoints and acceptance tests |
| MAP.md, Scripts/ | Blockout map |
| PUZZLE_SETUP.md, Source/cycberscaper/Puzzle/ | Phishing puzzle |
| ASSETS_FAB.md | Fab asset list |

## 3. Setup
1. Back up or commit your project.
2. Copy the handoff files into the folder that holds your `.uproject`.
3. Blueprint-only project? Use Tools > New C++ Class once, then close Unreal.
4. For this project, the module is `cycberscaper`. Keep puzzle classes under `Source/cycberscaper/Puzzle/` and use `CYCBERSCAPER_API` in both headers.
5. In `Source/cycberscaper/cycberscaper.Build.cs`, include these dependencies (already present in this checkout):
   `PublicDependencyModuleNames.AddRange(new string[] { "UMG", "Slate", "SlateCore", "AIModule" });`
6. Right-click the `.uproject` > Generate project files, then build "Development Editor".

## 4. Map
Enable the Python Editor Script Plugin, open a new **empty** level, run `Scripts/build_blockout.py` via Tools > Execute Python Script. Add a NavMeshBoundsVolume and save as `L_Campus`.
Rerunning replaces everything in the `CE_Blockout` folder.

## 5. Puzzle
Follow `PUZZLE_SETUP.md`. Test both paths: all correct opens the door; one mistake raises the alarm and allows a retry.

## 6. Assets
Use `ASSETS_FAB.md`. In the Fab Library choose Add to Project > Show all projects. If only Create Project is offered, create it, then Migrate the folder into your `Content`.

## 7. Workflow
- One checkpoint at a time, on a branch such as `cp03-phishing`.
- Track `*.uasset` and `*.umap` with Git LFS. Do not let two people edit the same asset.
- Ignore `Binaries/`, `Intermediate/`, `Saved/`, `DerivedDataCache/`.
- Merge only after the "Done when" test passes.

Prompt for a new AI agent:
> Read AGENTS.md and PROGRESS.md, then continue the current checkpoint in PLAN.md. Update PROGRESS.md before you stop.

## 8. Troubleshooting
| Problem | Check |
|---|---|
| Build fails | Read the first error in the Output window, not the last |
| PhishingTerminal missing in editor | Build succeeded? Restart the editor |
| E does nothing | You are inside the trigger, and the player is a possessed Pawn |
| Door stays shut | DoorToOpen is set and Door_Lab is Movable |
| Script will not run | Python plugin enabled and editor restarted |

## Status
The C++ and the Unreal map script have not yet been tested in Unreal. Enemy AI, saving and the other puzzles are not built yet (see PLAN.md).
