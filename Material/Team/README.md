# Soulforge: Until Morning

**Xuancheng Zhou and Liruichen Wang**  
Release 0.8.0 for Windows x64, written in C++17

Press **Q** to switch between Matter and Spirit at the same location. In the inn, the switch lets you speak to two sisters. During a fight, a well-timed switch can interrupt an attack and give you one stronger hit.

## Build and run

Extract the entire archive to a writable folder. On Windows x64, use PowerShell with the MSYS2 UCRT64 MinGW-w64 toolchain. Both `g++.exe` and `windres.exe` must be installed in the same toolchain directory. The build script looks on PATH, in the local MSYS2 UCRT64 installation and under `C:\msys64`. If necessary, prepend the correct UCRT64 `bin` directory to PATH in the current shell.

Open PowerShell **in the folder containing this README**. Run these commands in order.

```powershell
Set-Location .\Source
.\build.ps1 -Test
.\build\Soulforge.exe
```

The first script compiles the resource file, game and tests, then runs the regression checks. If the test script stops with an error, inspect the first failure before starting the game. To compile the game without the test executables, use `.\build.ps1` instead. Game data, art and sound generation are built into the executable. The normal build needs no Python, external engine, asset download or network connection.

### Alternative with Visual Studio

With the Visual Studio C++ desktop workload, Windows SDK and CMake 3.20 or newer, run the following **from Source**. The CMake test list and the PowerShell test list differ. The included test log comes from the PowerShell build.

```powershell
cmake -S . -B cmake-build -A x64 -DBUILD_TESTING=ON
cmake --build cmake-build --config Release --parallel
ctest --test-dir cmake-build -C Release --output-on-failure
.\cmake-build\Release\Soulforge.exe
```

## Try the game

1. The game starts in Chinese on a fresh profile. Open **设置**, select **语言**, and switch to **English**. Start a new journey in an empty slot.
2. Walk with **A / D**, jump with **Space**, and approach Lys beside the inn fire. Press **E** to speak, then **Q** to see Antea. Confirm dialogue choices with **Enter**.
3. During play, use **J** to attack and **K** to cast. Try **Q** near a tethered enemy when the white prompt appears. Strike within 1.6 seconds to use the counter.
4. Press **B** or **I** to inspect the bag. Use **1–4** for quick slots. A serving of Adi's tea restores up to 40 HP. At full health it stays in the bag.

Saves and settings normally live in `%LOCALAPPDATA%\Soulforge`. Tests use isolated save directories. The submission excludes player saves. Read [the English guide](Source/docs/PLAY_EN.md) for the remaining controls and routes.

## Submission files

| File | Contents |
| --- | --- |
| [Team report](Team-report.pdf) | Team responsibilities, class interactions and the results of the fresh build. |
| [Class responsibilities](Class-responsibilities.md) | All 31 structures in `src/game.h`, supporting modules and two worked examples with source locations. |
| [Tests and reproduction](Tests/Results.md) | Commands, expected behavior, observations and links to the run log. |
| [AI use and sources](AI-and-sources.md) | Contributions by feature, generated code, verification, tools and design references. |
| [Presentation](Soulforge_v4.pptx) | Allow about 12 minutes. Slides 1–9 follow Player and Enemy through a world shift and a collision. Slides 10–16 cover the main systems, object ownership, world structure, game modes, saved progress and the core library shared by the game and its tests. Click the picture on slide 17 in Slide Show view to start the embedded two-minute recording. Every slide has timed English and Chinese notes. |

## Source and data

The [Source](Source/) directory contains the versioned project at commit `a681ac4714f67e2df6ca234161d6674afe09cda7`. Keep its directory structure intact.

- [src](Source/src/) contains game logic and compiled-in data. For example, `world.cpp` builds rooms and spawn records, `catalog.inc` contains item descriptions, `backpack.cpp` defines recipes and `cjk_font.h` contains the bitmap glyphs. The compiler includes the `.inc` files through their parent source files.
- [assets](Source/assets/) holds the Windows icon, resource script and manifest. [tests](Source/tests/) holds automated checks and gameplay probes.
- [tools](Source/tools/) contains optional Python utilities. Pillow is needed to regenerate the icon or glyphs. The supplied versions are ready to compile.
- [docs](Source/docs/) and [the original project README](Source/README.md) preserve the game guides, world background, screenshots and historical release notes. The course test results are in [Tests](Tests/).
