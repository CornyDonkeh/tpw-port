# Teleport pads

Four themed teleporters move visitors to a chosen path tile: a Golden Statue for Jungle, a small Haunted Tower for Halloween, a shortened Space obelisk, and two leaning cards for Fantasy. Each occupies one pad tile with adjacent external entrance/exit arrows. Trips use the native teleport glitter; the Space pad also retains its lightning planes.

Enable **Teleport pads** in the launcher and buy the pad under **Rides**. Open its cafe-style panel, set **Excitement** from 0 to 100, then click the red rope button. The panel closes so you can click an ordinary path tile at least three tiles away. Right-click cancels. Visitors within 15 points of the selected excitement can use it. Trips are free by default; the normal price control remains available. A removed destination falls back to the local exit.

Route and excitement settings use the object's saved second sign field. Keep this mod and its content enabled for parks containing pads; removal is not a supported save conversion. Old experimental extra footprint cells are released only when still owned by that pad. Fantasy uses downloaded ride number 248; 256 is outside the native exclusive limit and can prevent loading a park.

## Source and content setup

This folder contains code and generation recipes, not retail models, textures, compiled service scripts, saves, or binaries. Content preparation is currently a manual maintainer step, not a one-click installer. Use your own game files. Build the companion engine hooks in the handoff with this mod registered in mods.cmake.

`tools/build-space.py` takes `--source` (the extracted Gold obelisk folder), `--service-script` (your locally prepared spapods.RSE service script from the spa work), and `--output` (a teleport-pads content folder). It renames the service script and generates the Space model and SAM configuration. The script input is not included; the runtime source handoff alone cannot recreate it.

`tools/build-themes.py` takes `--sources` (a folder with extracted `statue`, `tower`, and `cards` subfolders), `--levels` (your local data/levels directory), `--wad-tool` (tpw-decomp/devtools/wad.py), and the same `--output`. Sources are statue2, tower1 and the Gold cards model. It selects/scales the native meshes and gathers their locally available shared textures. Install the generated data tree under your launcher data folder's assets/teleport-pads directory. Do not upload that generated content.

## Photo mode (Windows)

For a promotional screenshot, close the game and run `tools/prepare-photo-mode.ps1 -DataFolder <normal-data-folder> -PhotoFolder <separate-photo-folder>`. It shares the other asset folders through junctions, copies the teleporters into Space, and copies the US profile's saves and launcher settings on first use. The photo folder must be outside the normal data folder. Use a fresh folder for a new snapshot; existing copied content is retained.

Launch your built tpw_launcher.exe with `--data <separate-photo-folder> --play us-pc`. Load a copied Space park, place all four pads near one another, and capture the screen with Win+Shift+S. Normal saves are separate; shared assets should be treated as read-only. This helper prepares files and does not launch the game itself.

## Validation

The user manually tested all four themed parks and confirmed all work after the Fantasy ride-number fix. The local launcher build succeeded. Photo-mode file preparation was checked; no automated photo game session or fresh US/European/Gold verifier/playtest sweep was run. This is a source review handoff, not an upstream-ready code PR.
