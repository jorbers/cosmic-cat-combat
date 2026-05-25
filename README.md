# Cosmic Cat Combat

Cosmic Cat Combat is a Qt/C++ fixed shooter built with `QGraphicsScene`, timer-driven boss logic, and Qt Multimedia audio, wrapped in the exact amount of Popcat-vs-Larry nonsense a portfolio project can legally contain. Move vertically, pop-fire projectiles, survive Evil Larry's shots, and win before he bullies his way across the arena.

![Gameplay](docs/images/CCC-win-lose-gameplay.gif)

## Technical Highlights

- `QGraphicsScene` / `QGraphicsView` gameplay loop with sprite-based rendering and focused keyboard input.
- Timer-driven state machine for Larry's peek, monologue, attack, victory, and defeat phases.
- Qt Multimedia integration for background music, boss audio cues, pop effects, victory, and defeat sounds.
- Tick-based projectile movement and collision detection across player, boss, and enemy shots.

## Gameplay

Popcat starts on the left side of the arena while Larry peeks in from the right. If the player hits Larry, he transforms into Evil Larry, plays a short monologue, then enters attack mode. During the fight, Larry bounces vertically, advances toward Popcat, and fires enemy projectiles. The player wins by landing enough hits before losing all health or letting Larry cross the arena.

## Features

- Sprite-based arcade gameplay with Popcat, Larry, Evil Larry, and projectile effects.
- Keyboard-controlled movement and rapid-fire mouth animation.
- Boss behavior with multiple states: peek, retreat, monologue, attack, victory, and defeat.
- Player and boss health bars.
- Collision detection between projectiles and game characters.
- Sound effects, looping background music, victory audio, and defeat audio through Qt Multimedia.
- Main menu, login, signup, profile/setup screen, game screen, replay flow, and scoreboard navigation.
- Local in-memory player profiles with avatar selection, birthday message, score history, and best-time tracking.
- Qt resource bundling for images and audio through `resources.qrc`.

## Controls

| Key | Action |
| --- | --- |
| `Up Arrow` | Move Popcat up |
| `Down Arrow` | Move Popcat down |
| `Space` | Open Popcat's mouth and fire projectiles |

## Screenshots

### Main Menu
![Main menu](docs/images/main-menu.png)
Rainbow chaos. Sign up, log in, or dive straight in.

### Gameplay
![Gameplay](docs/images/gameplay2.png)
Move vertically, spam space, survive Larry's advance.

### Sign Up
![Sign up](docs/images/sign-up.png)
Local profile creation. Pick a cat, enter a name, get in.

### Login
![Login](docs/images/login-page.png)
Come back for your scores. Larry remembers you.

### Scoreboard
![Scoreboard](docs/images/scoreboard.png)
Arcade-style leaderboard. Best time wins.

## Tech Stack

- C++
- Qt 6.9.0
- qmake
- Qt Widgets
- Qt Graphics View Framework
- Qt Multimedia
- Qt Designer `.ui` files
- Qt resource system `.qrc`
- macOS / Apple Clang

## Project Structure

```text
Cosmic_Cat_Combat/
  Cosmic_Cat_Combat.pro    qmake project file
  main.cpp                 Qt application entry point
  forms.*                  Top-level stacked-widget navigation
  mainwindow.*             Main menu
  loginwindow.*            Login screen
  signupwindow.*           Signup/profile creation screen
  setgame.*                Player profile, score summary, play entry screen
  gamepage.*               Hosts the QGraphicsView and creates the game scene
  gamescene.*              Scene, background, music, win/lose transitions
  cat.*                    Player character, input, health, firing
  larry.*                  Boss behavior and attack-state logic
  pew.*                    Projectile movement and collision
  player.*                 Player profile model
  playermanager.*          In-memory player/profile manager
  resources.qrc            Image and audio resource manifest
  assets/                  Gameplay images and audio files
  catpics/                 Avatar and UI image assets
```

## Architecture Notes

The application starts in `main.cpp`, creates a `QApplication`, and shows the `forms` widget. `forms` owns the high-level navigation through a `QStackedWidget`, switching between the main menu, login, signup, setup/profile screen, and game screen.

`gamepage` creates the playable scene by instantiating `GameScene`, wrapping it in a `QGraphicsView`, and adding the two primary game objects: `Cat` and `Larry`.

`Cat` handles keyboard input directly through Qt graphics item focus. Arrow keys move the player vertically, while the spacebar toggles the mouth animation, plays pop audio, and creates `Pew` projectiles.

`Larry` works like a small timer-driven state machine. He peeks into the scene, retreats if not hit, transforms after the first hit, waits through an audio monologue, then enters attack mode. In attack mode, Larry moves vertically, speeds up over time, advances toward Popcat, and periodically fires enemy projectiles.

`Pew` owns projectile movement on a `QTimer`. It checks collisions every tick and routes hits to either `Larry::hitByPew()` or `Cat::takeDamage()` depending on which side fired the projectile.

`GameScene` coordinates scene-level behavior: background image, round timing, background music, victory/defeat overlays, and replay/menu/scoreboard signals.

## Build Requirements

- macOS
- Qt 6.9.0
- `QTDIR` set to your Qt 6.9.0 macOS install directory. For example:

```sh
export QTDIR="$HOME/Qt/6.9.0/macos"
```

- A local macOS `AGL.framework` stub created at `~/StubFrameworks/AGL.framework`.

Create the stub before building:

```sh
mkdir -p ~/StubFrameworks/AGL.framework
echo 'void _AGLStub(void){}' > /tmp/agl.c
clang -dynamiclib -o ~/StubFrameworks/AGL.framework/AGL /tmp/agl.c \
  -install_name /System/Library/Frameworks/AGL.framework/AGL
```

The current `.pro` file contains a `macx` block that points qmake/linker flags at `$(HOME)/StubFrameworks`.

## Build Commands

```sh
# Create AGL stub (one-time setup)
mkdir -p ~/StubFrameworks/AGL.framework
echo 'void _AGLStub(void){}' > /tmp/agl.c
clang -dynamiclib -o ~/StubFrameworks/AGL.framework/AGL /tmp/agl.c \
  -install_name /System/Library/Frameworks/AGL.framework/AGL

# Build
export QTDIR="$HOME/Qt/6.9.0/macos"
$QTDIR/bin/qmake Cosmic_Cat_Combat.pro
make

# Run
open Cosmic_Cat_Combat.app
```

If you build in another directory, keep the same relative path to `Cosmic_Cat_Combat.pro` or pass the absolute path to the `.pro` file.

## Known Limitations

- The project currently targets a macOS/Qt setup: Qt 6.9.0 plus a local `AGL.framework` stub.
- The `AGL.framework` workaround exists because of a Qt 6.9.0 / newer macOS SDK mismatch. Without the stub framework and the `macx` linker flags in the `.pro` file, linking can fail with `ld: framework 'AGL' not found`.
- The build expects the stub at `~/StubFrameworks/AGL.framework`.
- Player profiles and scores are stored in memory only. They reset when the app exits.
- Login/signup is a lightweight local profile flow, not secure account authentication.
- Passwords are stored as plain text in memory during a session.
- Include casing is not fully portable yet. Some includes differ in capitalization from filenames and should be normalized before Linux or case-sensitive filesystem support.
- There is no automated test suite or CI build workflow yet.
- Gameplay balancing, replay cleanup, and UI polish are still early-stage.

## Future Improvements

- Add persistent local profile and score storage using JSON or `QSettings`.
- Normalize include casing and formatting with `.clang-format`.
- Add a release build configuration and CI smoke build.
- Improve game-over cleanup and replay lifecycle.
- Add more enemy patterns, visual feedback, and score display during gameplay.
