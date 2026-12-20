# AI use and sources

## Who did what

The team reports the following division of work for **Soulforge 0.8.0**. These credits apply to features. Several features share the same C++ files, so a file can contain code from more than one contributor.

| Contributor | Contribution | Examples in this submission |
| --- | --- | --- |
| **Xuancheng Zhou** | Wrote all nonvisual character logic for the protagonist, NPCs, enemies and bosses. Designed the world and its lore, the story, the visual style and the artwork. | Player movement and shifting, NPC interactions and message delivery, enemy targeting, attack phases and counters. See [game.cpp](Source/src/game.cpp), [veil.inc](Source/src/veil.inc), [wild.cpp](Source/src/wild.cpp) and [tether.inc](Source/src/tether.inc). |
| **Liruichen Wang** | Wrote all item-related code, including the item catalog, inventory, gathering, trading, crafting, equipment, consumables and quick slots. | Recipe costs and unlocks, stock checks, item use and persistent inventory. See [backpack.h](Source/src/backpack.h), [backpack.cpp](Source/src/backpack.cpp), [catalog.inc](Source/src/catalog.inc), [harvest.inc](Source/src/harvest.inc) and [market.inc](Source/src/market.inc). |
| **GPT-6.3 Astra** | Generated all remaining game and project code, including character animation, rendering and visual effects, the Windows platform layer, audio, world construction, general save infrastructure, build tooling and automated tests. | See [main.cpp](Source/src/main.cpp), [render.cpp](Source/src/render.cpp), [render_wayfarer.inc](Source/src/render_wayfarer.inc), [audio.cpp](Source/src/audio.cpp), [score.cpp](Source/src/score.cpp), [world.cpp](Source/src/world.cpp), [build.ps1](Source/build.ps1) and [tests](Source/tests/). |

For example, Zhou specified how a creature responds when the player crosses worlds. The generated animation and drawing code displays that reaction. Wang implemented the checks that decide whether an item can be used. The generated save infrastructure writes the resulting game state.

## How AI was used and checked

**Development.** The team identified the development model as GPT-6.3 Astra. It generated the implementation outside the two students’ assigned code areas. The repository does not retain a full prompt history or per-line authorship record. The assignments above reflect the team's account.

**Course materials.** OpenAI Codex helped inspect the source, prepare the slides and bilingual notes, automate and encode the gameplay recording, draft the documentation and individual writing guides, run checks and assemble the submission. The individual sheets are for handwritten work. Each student reviews the logic and gives their own assessment of the other member.

**Verification.** A clean copy of the 399 submitted source and data files was built with GCC 16.2.0. The script ran the game’s smoke and platform checks, progression, localization, inventory and character tests, scripted routes, combat probes, audio and animation checks. The [results](Tests/Results.md) identify the commands and log lines. The [class table](Class-responsibilities.md) maps behavior to source locations. The verification included these comparisons.

- The counter rule in `src/tether.inc` consumes the opening on one hit. [The twin test](Source/tests/twin_tests.inc) checks both directions, the second hit, the expiry and the absence of a second reward.
- The item code checks every required ingredient before subtracting any. [The inventory test](Source/tests/adventure_tests.cpp) compares the resulting stock to an independently calculated inventory for all 26 recipes and checks the saved data after reloading.
- All 17 slides have timed English and Chinese notes. In PowerPoint, the embedded video stayed paused on entry to slide 17 and played when started manually. Its bytes match the standalone MP4.
- We recorded the Cinder Warden fight with scripted inputs and the original combat rules. At 1:08 the player dashes through a charge, at 1:11 jumps over a ground wave and at 1:17 runs beneath a hammer leap. Health stayed at 100 throughout all 7,200 game updates.

## Code, dependencies and assets

No copied third-party game source was identified in the submitted files or reported by the team. The project builds against the C++17 standard library and the Windows system libraries listed in [CMakeLists.txt](Source/CMakeLists.txt). The repository contains no separately bundled game engine. This is a record of the available sources and toolchain.

| Resource | Origin and use |
| --- | --- |
| Source and data | The team's [Soulforge repository](https://github.com/ithinkyuri514-ctrl/C-Games/tree/a681ac4714f67e2df6ca234161d6674afe09cda7), also included in full under [Source](Source/). The local copy is sufficient to build the game. |
| Compiler and OS | MSYS2 UCRT64 supplies GCC and GNU windres. The executable links to GDI32, User32, WinMM, Shell32, Msimg32 and Imm32. Visual Studio and CMake offer a second build route. |
| Art and screen captures | Zhou designed the art direction, characters and settings. The program draws the scenes, sprites, effects and animation using its own renderer. The [icon utility](Source/tools/generate_icon.py) draws the application icon with Pillow. Game screenshots in the guide and presentation come from this project. |
| Text | [The font utility](Source/tools/build_cjk_font.py) uses Pillow and defaults to Windows SimSun. Regenerating the 2,094 bitmap glyphs with that default reproduced the checked-in [glyph table](Source/src/cjk_font.h) after line-ending normalization. The source package does not include a Windows font file. The presentation uses Segoe UI. |
| Audio | The project synthesizes the music and effects in [score.cpp](Source/src/score.cpp) and [audio.cpp](Source/src/audio.cpp). The video uses the game's own audio. |
| Recording | A scripted run used seed 19 and 60 game updates per second. The capture used the project's game, renderer and audio code. FFmpeg encoded the native 960 × 540 frames at 30 fps with nearest-neighbor scaling to 1920 × 1080, H.264 video and AAC audio. The clip runs for 120 seconds. |

## Design references

The [project design notes](Source/docs/ROADMAP_10H.md#设计参考) identify five pages used as design references. These entries describe ideas the team studied.

- Terraria Wiki, [Underground Cabin](https://terraria.wiki.gg/wiki/Underground_Cabin) and [Dungeon](https://terraria.wiki.gg/wiki/Dungeon). Architectural details help players infer what a room is used for and where an entrance might be.
- Terraria Wiki, [Liquid](https://terraria.wiki.gg/wiki/Liquid). The team considered water boundaries when designing enclosed pools and protected shoreline tiles.
- [Animal Well](https://store.steampowered.com/app/813230/ANIMAL_WELL/). Environmental clues informed the way players discover optional paths.
- [SteamWorld Dig 2](https://store.steampowered.com/app/571310/SteamWorld_Dig_2/). Mining and revisiting earlier areas informed the resource and exploration loop.
