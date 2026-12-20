# Soulforge — Until Morning

## Class responsibilities and collaboration

Soulforge is a C++17 action game for Windows. The player can switch between Matter and Spirit in the same location. A switch can reveal a path, change who is present or interrupt an enemy attack. The `Game` object coordinates these changes so that movement, combat and the story use the same world state.

This guide covers all 31 structures defined in `src/game.h` in release 0.8.0. Names omit the common `sf::` prefix. The **Lines** column refers to that header. Other source references give the filename and line number under `src/`, unless a different directory is shown.

## Runtime and ownership

The Windows entry point `wWinMain` creates separate `Game`, `Renderer`, `Audio`, `Display` and `Keyboard` objects. The main loop samples input, runs the simulation in steps of 1/60 second and presents the latest frame. If several steps run before a redraw, only the first step receives a new key press. See `main.cpp:476–512`.

| Structure | Lines | Responsibility and relationships |
| --- | --- | --- |
| `Game` | 147–179 | Owns one `Player`, one `Save` and the active subsystem states by value. Its vectors own rooms, enemies, projectiles, particles, floating messages and sound events. It updates these objects, handles mode changes and reads and writes saves. |
| `Input` | 39–46 | Carries held keys, new presses and pointer actions. `Keyboard::sample` produces a value. `Game::update` accepts a constant reference and makes a local copy for the current mode. See `main.cpp:146–174` and `game.cpp:671–680`. |
| `SettingsMenu` | 31–35 | Defines the settings rows and their screen coordinates. Input handling and drawing use the same geometry so each visible option matches its click area. See `game.cpp:688` and `render.cpp:522`. |
| `SoundEvent` | 134 | Pairs a sound ID with a volume. `Game::sound` appends events to `Game::sounds`. The main loop passes them to `Audio::play` and clears the queue. See `game.cpp:81` and `main.cpp:505–506`. |

## Characters, movement and combat

| Structure | Lines | Responsibility and relationships |
| --- | --- | --- |
| `Player` | 81 | Stores position, velocity, health, energy, equipment and action timers. Its `rect()` returns a 12 × 22 pixel collision box. `Game::updatePlayer` applies input and checks whether the player can change worlds. See `game.cpp:275–282, 415–436`. |
| `Enemy` | 60–67 | Stores one opponent's identity, health, attack phase, warning time, aim and status effects. Its collision box depends on its kind. `Game::updateEnemies` selects the behavior for each opponent. See `world.cpp:20–25` and `game.cpp:515–595`. |
| `Projectile` | 68 | Tracks a shot's motion, lifetime, damage, allegiance and world. `activeIn()` checks which world the shot affects. `Game::updateProjectiles` resolves impacts and removes expired shots. See `game.cpp:597–634`. |
| `ActorMotion` | 73–80 | Holds temporary pose data for walking, landing, taking damage, casting and swinging a weapon. `Game` updates these timers separately from the player's combat timers. See `game.cpp:415–419`. |
| `Trait` | 82 | Describes an inheritable ability in the trait catalog. `Save::traits` keeps the selected IDs. `Game` checks those IDs when applying bonuses. See `world.cpp:68` and `game.cpp:45, 83, 792`. |
| `Rect` | 26–27 | Represents a rectangular hitbox. Both character types return it by value. The free function `overlaps` compares boxes during combat. See `game.cpp:618–619`. |
| `Vec` | 25 | Defines a pair of floating-point coordinates. The current character and projectile records store their coordinates directly in `x` and `y` fields. |
| `Particle` | 69 | Describes a short-lived visual effect with a position, velocity, color and size. `Game::burst` creates particles and `Game::update` removes them as they expire. See `game.cpp:82, 716`. |
| `FloatText` | 70 | Carries a temporary message, color, position and lifetime. Combat creates damage numbers and status labels that rise and disappear. See `game.cpp:318–326, 716`. |

### How Player and Enemy share movement

`Player` and `Enemy` are independent structures. Both expose coordinates, velocity, a grounded flag and `rect()`. The compiler instantiates the function template `moveOnGrade` for each type. This lets both use the same terrain collision algorithm while `Game::movePlayer` handles the player's jumps and `Game::moveEnemy` enforces guardian arena limits. The template parameter `Actor` names the type passed to the function. Neither structure inherits from an `Actor` class. See `movement.inc:2–16, 81–101`.

## World and travel

| Structure | Lines | Responsibility and relationships |
| --- | --- | --- |
| `Room` | 59 | Owns terrain, districts, buildings, supports, objects and spawn records. `Room::at` looks up a tile. `Game::room()` returns a constant reference to the room selected by `roomId`. See `world.cpp:11–18` and `game.h:178`. |
| `District` | 49 | Identifies a stretch of the mainland by source room, horizontal offset, width, biome and name. World construction places several districts in a continuous room. See `world.cpp:580–591`. |
| `Building` | 52–57 | Records a building's style, tile position, width, floor count and variation seed. The stairs module uses the dimensions to locate climbable flights. See `stairs.h:41–74`. |
| `Support` | 58 | Records the column, top and foot of a structural support. Scaffolding uses it for drawing and mining checks protect the base. See `render_scaffolds.inc:5` and `harvest.inc:25`. |
| `Object` | 47 | Describes an interaction point such as a forge, door or speaker. `Game::interact` checks requirements and selects the action by object kind. See `game.cpp:348–403`. |
| `Spawn` | 48 | Provides an enemy's starting position, kind and ID. On room entry, `Game` checks defeat records and creates live enemies in its own vector. See `game.cpp:60–69, 136–148`. |
| `Stairway` | 135–139 | Keeps the current stair flight, direction, height and key-release state. `stairs::climb` uses it to guide the player between landings. See `stairs.h:44–86`. |
| `Crossing` | 141–146 | Describes a transition by type, origin, direction and elapsed time. `PassageObserver` detects a change of place or world. `Renderer::cross` uses the result to draw the transition. See `game.cpp:636–670` and `render_passage.inc:39–40`. |

## Progress, conversations and trade

| Structure | Lines | Responsibility and relationships |
| --- | --- | --- |
| `Save` | 83 | Holds the world seed, checkpoints, equipment, inventory, story records and defeat flags. `Game::writeSave` serializes progress. `Game::continueGame` restores equipment and rebuilds the scene at a checkpoint. See `game.cpp:113, 149–171`. |
| `QuestView` | 85 | Combines an objective, reward, progress state and destination for the quest screen. `questEntries` derives these values from the current game. See `story.cpp:58`. |
| `DialogueView` | 110 | Provides the speaker, title, current line and available responses. `dialogueView` prepares the text and `chooseDialogue` applies the chosen response. See `story.cpp:140–164`. |
| `LoreEntry` | 112–115 | Groups journal text with a section and illustration ID. `journalEntries` builds the collection and `turnJournal` handles navigation. See `story.cpp:239, 283`. |
| `veil::Meeting` | 89–97 | Identifies a meeting point and the world being previewed. The map resolves its occupant for that world. `Game::destination` keeps a selected meeting as a route marker. See `meetings.inc:21–43` and `game.h:174`. |
| `veil::Portrait` | 101–103 | Holds the memory, title, action and progress text that `veil::describe` prepares for a selected meeting. See `contacts.inc:91`. |
| `veil::Visit` | 105 | Pairs a `Meeting` with its region and row so the portrait browser can move through known contacts. See `contacts.inc:4–16`. |
| `ShopItem` | 116–117 | Defines a product's description, base price, category, item ID and boss requirement. `Game::purchase` checks the catalog and applies the purchase. See `game.cpp:84–103`. |
| `market::Token` | 120–124 | Describes a keepsake, its repair materials and its reward. `market::stage` reads the player's saved progress to determine what can happen next. See `market.inc:53–87`. |
| `market::Visit` | 126 | Stores which stall view and selection are active. `market::greet` initializes the visit and `market::input` handles the current transaction. See `market.inc:89–102`. |

## Supporting modules

The build groups game rules in `SoulforgeCore`, drawing in `SoulforgeArt` and the Windows entry point and audio output in the executable. The following modules work with the state above. Names such as `wild` and `pack` identify C++ namespaces whose functions take references to the objects they use. See `CMakeLists.txt:7–25`.

| Module or type | Responsibility and key dependency | Source |
| --- | --- | --- |
| `Keyboard`, `Display` | Collect keyboard and mouse input and present the frame. `Display` borrows a pointer to the renderer created in the main loop's enclosing scope. | `main.cpp:37–38, 86–99, 146–174, 476` |
| `Renderer` | Owns the pixel buffers and reads a `const Game&` to draw terrain, characters, effects and the interface. | `render.h:5–16`, `render.cpp:622–660` |
| `Audio`, `score::Ensemble` | `Audio` owns its implementation through a unique pointer. The implementation mixes sound requests with music. `score::scene` derives a music cue from the current game. | `audio.h:6–18`, `audio.cpp:28–43, 162–168, 206–207`, `score.cpp:14–22` |
| `makeWorld`, `arc`, `stairs` | Build the rooms and supply the bridge profiles and staircase geometry used for movement and drawing. | `world.cpp:306–307`, `arcades.h:8–24`, `stairs.h:32–44` |
| `wild`, `bell` | Select creature actions, run timed attacks and handle guardian patterns. `Game` selects a behavior at runtime using enemy data and calls the corresponding function directly. | `game.cpp:515–550`, `wild.cpp:124–164`, `rites.cpp:188`, `bell_combat.inc:43–63` |
| `pack` | Keeps persistent stock and belt assignments in `Save::bag`. Temporary selection, targeting and effect timers live in `Game::kit`. Recipes and item functions act on these records. | `backpack.h:26–79, 89–116`, `backpack.cpp:157–220` |
| `city` | Runs Downbell investigations, witness interviews, puzzles and encounters. `city::Journal` holds progress. `city::State` holds current locations, clues and puzzle boards. | `chronicle.h:129–148, 219–238`, `hearth.cpp:41–66`, `machines.cpp:98`, `lanterns.cpp:65`, `chronicle_combat.cpp:103` |
| `wake`, `west`, `cage` | Manage hidden-room visits, the western area and rescue cart puzzles. Their functions update the current visit and record progress in `Save`. | `wake.h:24–49, 112–123`, `west.h:16–39`, `cage.cpp:52–62, 106–113` |
| `harbor`, `palm`, `ferry` | Handle story scenes, bedside gestures and river journeys. `bell::State` holds the active film, gesture trace and ferry journey. `bell::Record` preserves decisions and travel progress. | `bell.h:26–41, 54–63`, `harbor.cpp:73–123`, `palm.h:34–43`, `ferry.h:65–98` |
| `tow`, `loft`, `fathoms`, `tide`, `tram` | Handle towlines, rooftop flight, diving, coastal lights and tram visits. `Game` holds current movement and visit data. `Save` keeps long-term route and collection records. | `game.h:83, 148–151, 163`, `tow.h:21–35`, `rooftops.h:33–44`, `fathoms.h:21–26`, `tide.h:15–22`, `tram.h:12–23` |
| `duet`, `relay` | Record a strike or a short movement sequence and replay it across worlds. `Game::refrain` holds the attack and `Game::echoTrack` holds the movement. | `duet.h:29–48`, `relay.h:14–32`, `game.cpp:405, 431` |
| Story and localization | Build quests, conversations and journal pages. `translate` selects text for the language passed by the renderer. | `story.cpp:58, 140, 283`, `render.h:13`, `i18n.cpp:338` |

## Two examples of collaboration

### How the player interrupts a tethered enemy

1. A creature starts an attack. `wild::behave` records the player's position, sets the enemy's phase to 1 and starts a warning timer. A glowing knot with a Q prompt appears above a tethered enemy. See `wild.cpp:144–148` and `render_wild.inc:268–289`.
2. The player presses Q. `Game::updatePlayer` checks the cooldown and calls `canShift()` to test the player's collision box against the destination world. A successful change triggers `veilCrossed()`. See `main.cpp:163` and `game.cpp:275–282, 404–405, 429–436`.
3. `wild::shift` changes the creature's form on the same `Enemy` record, preserving its health. If the creature is nearby, still winding up and free to move, the shift interrupts the attack and opens a 1.6-second counterattack window. See `tether.inc:30–48`.
4. The next qualifying hit consumes the opening. `wild::unravel` multiplies that hit's damage by 1.5 and restores up to 8 energy. The test checks both directions for all eight pairs, including the second hit and the reward after defeat. See `game.cpp:299–306`, `tether.inc:62–69` and `tests/twin_tests.inc:5–42`.

### How the player crafts and uses Adi's tea

1. The recipe makes two servings from two units of Red dew and one of Moth silk. `pack::craft` checks stock and capacity before deducting ingredients, adding the tea to `Save::bag` and calling `Game::writeSave`. See `catalog.inc:9, 13, 16` and `backpack.cpp:28–29, 157–181`.
2. A number key selects a belt slot. During play, `pack::tick` looks up that slot in `Inventory::hot` and calls `pack::use` with the item ID. See `backpack.h:41–45` and `harvest.inc:307–316`.
3. At 35 out of 100 health, one serving raises the player's health to 75. The function consumes one serving, queues a sound and saves the inventory. At full health it keeps the tea. The inventory test exercises both outcomes and checks that belt assignments and quantities survive a reload. See `backpack.cpp:183–191, 210–220` and `tests/adventure_tests.cpp:55–61, 80–81`.
