# Into Oblivion X

Into Oblivion, the side-scrolling shooter written for the 2003 Retro Remakes competition, moved from its 2003
engine (`D:\gameengine\IOX2021`, Direct3D 9, DirectInput and FMOD) onto today's CommonLibraries.  `PortPlan.txt`
says how and where the port is.

- `Libraries\IntoOblivionLib` is the game with no window: its scene (`IOXScene`) and the canvas draw that shows it
  from the 2003 game's eye (`IOXCanvasDraw`).
- `IntoOblivion` is the app: `IntoOblivion.sln` (MSVC x86 and x64, GCC x64 for Linux, and Reference, drawn into
  memory with no screen) and its `CMakeLists.txt`.  It runs from `IntoOblivion\IntoOblivion`.  Escape quits.
- `Tests\TestIntoOblivionLib` tests the library with no window.
- `Tools\ConvertTextures` made `Data\Textures` from the 2003 game's textures.
- `iox.py` builds the app in Release x64 with CMake into `..\build\IntoOblivion` and runs it, with the arguments after
  `run --`.

The app's arguments:

| Argument | Does |
|---|---|
| `--fullscreen` | Starts fullscreen; Alt+Enter changes it as it runs. |
| `--no-vulkan` | Draws the scene with the rasteriser. |
| `-gdi` | Presents the window with GDI, or X11Lib on Linux, not Vulkan. |
| `--snapshot <file>` | Saves the window as a PNG after a few ticks, with the game standing still. |
| `--snapshot-x <x>` | Where in the level the snapshot is taken, its start without this. |
| `--exit` | Closes the window once the snapshot is saved. |

The repository sits beside `CommonLibraries`, whose projects the solutions build.

| Files | Are | From |
|---|---|---|
| `Data/Meshes/*.DRG` | Generated | IOX2021's `data/meshes/*.DRG` (the 2003 engine's mesh files), converted to scene files (version 2) by CommonLibraries' `Tools/ConvertOldDragon/ConvertAll.py`, run with no arguments after building `ConvertOldDragon.sln` Release\|MSVC-x64.  The link trees became connections; LevelOne's camera and three lights came across.  `LevelOneCollision.DRG` is the level's collision mesh as a plain mesh.  IOX2021's `LevelOneCollisiona.DRG`, the same boundary turned and moved off the level, which the game never loaded, isn't converted. |
| `Data/Textures/*.png` | Generated | IOX2021's `data/textures` (each a `.rad` header and a `.raw` of B, G, R, A bytes), converted by `Tools/ConvertTextures`: build `ConvertTextures.sln` Release\|MSVC-x64 and run `Tools\ConvertTextures\x64\Release\ConvertTextures.exe ..\IOX2021\data\textures Data\Textures` from here.  The pixels and their alpha are as they were, top row first.  `congratulations.png` was never shown by the game. |
| `Data/Sounds/*.wav` | The 2003 game's | IOX2021's `data/sfx`, byte for byte: the 21 sound effects.  Who made them isn't recorded. |
| `Data/Music/IO-ingame.xm` | Third-party | IOX2021's `data/music`, byte for byte: "Baked Beams by DRAX" (Thomas Mogensen), remixed, as `title1.png` credits it; MadTracker 2.0, XM 1.04. |
| `Data/Music/IO-theme.xm` | The 2003 game's | IOX2021's `data/music`, byte for byte: "BACKFLIP", the title music; MadTracker 2.0, XM 1.04.  The file doesn't name its author. |
