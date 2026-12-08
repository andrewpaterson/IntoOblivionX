# Into Oblivion X

Into Oblivion, the side-scrolling shooter written for the 2003 Retro Remakes competition, moved from its 2003
engine (`D:\gameengine\IOX2021`, Direct3D 9, DirectInput and FMOD) onto today's CommonLibraries.  `PortPlan.txt`
says how and where the port is.

- `Libraries\IntoOblivionLib` is the game with no window: its scene (`IOXScene`) and the canvas draw that shows it
  from the 2003 game's eye (`IOXCanvasDraw`).
- `IntoOblivion` is the app: `IntoOblivion.sln` (MSVC x86 and x64, GCC x64 for Linux, and Reference, drawn into
  memory with no screen) and its `CMakeLists.txt`.  It runs from `IntoOblivion\IntoOblivion`.  Escape quits.
- `Tests\TestIntoOblivionLib` tests the library with no window.
- `iox.py` builds the app in Release x64 with CMake into `..\build\IntoOblivion` and runs it.

The repository sits beside `CommonLibraries`, whose projects the solutions build.

| Files | Are | From |
|---|---|---|
| `Data/Meshes/*.DRG` | Generated | IOX2021's `data/meshes/*.DRG` (the 2003 engine's mesh files), converted to scene files (version 2) by CommonLibraries' `Tools/ConvertOldDragon/ConvertAll.py`, run with no arguments after building `ConvertOldDragon.sln` Release\|MSVC-x64.  The link trees became connections; LevelOne's camera and three lights came across.  `LevelOneCollision.DRG` is the level's collision mesh as a plain mesh; `LevelOneCollisiona.DRG` is a copy of it the game never loaded. |
