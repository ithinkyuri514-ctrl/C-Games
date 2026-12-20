# Regression results for Soulforge 0.8.0

**Outcome.** The clean build and all 13 test invocations in [build.ps1](../Source/build.ps1) completed with exit code 0. The additional localization source scan also passed. The counts below describe different groups of checks and should not be added together.

The run used a separate copy of the submitted files on Windows x64 (build 26300), PowerShell 7.7.0, MSYS2 UCRT64 GCC 16.2.0 targeting x86_64-w64-mingw32, GNU windres and C++17 with optimization level O2. Each automated game test uses an isolated save directory. The source snapshot is commit `a681ac4714f67e2df6ca234161d6674afe09cda7`.

## Reproduce the run

From the folder containing the team README, run the first two commands in PowerShell. The third is a separate data check requiring Python 3. The submitted build used Python 3.12 for that check.

```powershell
Set-Location .\Source
.\build.ps1 -Test
python .\tools\check_i18n.py
```

The script compiles the game and nine test executables. It runs the game twice in test mode, invokes each test executable and runs two of them under a second configuration. Any nonzero exit stops the script. The accompanying [run.txt](run.txt) preserves the output order. Only the local executable path and the temporary save path on lines 1 and 32 were shortened. The line numbers below count blank lines.

| Test invocation | Observed result | Log lines |
| --- | --- | ---: |
| Soulforge --smoke-test | 30 checks passed, including doors, a new journey, movement, a rendered frame and a save. Zero failures. | 2–33 |
| Soulforge --platform-test | 24 checks passed, including keyboard, mouse, window resizing and graphics resources. Zero failures. | 34–61 |
| SoulforgeTests | All 37 progression groups passed, including damaged saves, old saves and a 13,000-tick stress case. | 62–99 |
| SoulforgeLocalizationTests | Checked 778 English and Chinese phrases. Zero missing glyphs, untranslated phrases or unexpected English changes. | 100–102 |
| SoulforgeField | Passed the eight twin pairs in both directions, eight letter exchanges, all 26 recipes and the geometry checks for 120 cases. | 103–133 |
| SoulforgePilot 3468 2 1 | Completed two cases in 35,627 ticks. No deaths. | 134–136 |
| SoulforgePilot 3468 2 1 0 1 | Completed two cases in 35,678 ticks. Reload recovered two prints and one signed record. | 137–140 |
| SoulforgeSeven | All eight rooms completed with three approaches each, for 24 runs with no deaths. | 141–164 |
| SoulforgeCombatProbe | Nine wins from nine isolated encounters, no timeouts. | 165–187 |
| SoulforgeCombatProbe --campaign-build | Three wins from three final-boss trials with preset equipment. | 188–206 |
| SoulforgeScore | 13 scores passed stereo, timing and deterministic playback checks. | 207 |
| SoulforgeBell | Mechanisms, copied moves, travel, save migration and 12 towline crossings passed. | 208–244 |
| SoulforgeMotion | Completed 112 strike combinations plus movement, facial expression and reduced-motion checks. | 245–250 |

## Feature checks

Each row below gives the setup, the expected state and the observed test outcome. Run `.\build\SoulforgeField.exe` from Source after the test build to repeat these checks. The linked test functions contain the individual assertions.

| Scenario | Expected behavior | Result and evidence |
| --- | --- | --- |
| Change worlds during a twin’s warning, then hit twice | Health survives the switch. The first hit deals 1.5 times adjusted damage. The second deals normal damage. Only the first adds up to eight energy. | Passed for eight pairs in both directions. [checkTwins, lines 5–42](../Source/tests/twin_tests.inc) |
| Change worlds during dialogue or into a wall | A dialogue shift grants no counter. A wall blocks the shift. An unused opening expires after 99 test ticks. | Passed. [checkTwins, lines 46–60](../Source/tests/twin_tests.inc) |
| Switch speakers while talking, then deliver a message | A speaker change alone leaves stock and message flags unchanged. Confirming delivery adds 16 shards once. | Passed at eight locations. [checkWitnesses, lines 18–54](../Source/tests/wake_tests.inc) |
| Put two servings of tea on shortcut 4 | At full health both remain. Starting at 35 HP, the player reaches at least 75 HP and has one serving left. | Passed. [checkInventory, lines 55–61](../Source/tests/adventure_tests.cpp) |
| Try invalid recipes, craft every recipe and reload | Reject invalid, underfunded, duplicate equipment and out-of-range forge requests. Deduct only the recipe costs. Preserve inventory, slots and unlocks on reload. | Passed for all 26 recipes. [checkInventory, lines 62–83](../Source/tests/adventure_tests.cpp) |

## Data checks and limits

The [static scan](data-checks.txt) found 562 exact translation keys, 2,094 embedded glyphs and zero issues. Regenerating the glyph table into a scratch file with the default SimSun font and Pillow 13.0.0 produced the same text as the submitted header after normalizing line endings.

The combat probes read game state and use predefined starting conditions. They show that these encounters can be won under the tested conditions. Human difficulty and full-game completion time remain unmeasured by this run. The route tests played two cases per configuration. The 120-case figure describes map validation. Older release checks in [the project verification notes](../Source/docs/VERIFICATION.md) are separate from this run.
