# Wordstrike

Wordstrike is a 2D typing and dodging game for Windows, written in C++17 with SFML and Box2D. It was made by a group of three for the Games Engineering module (SET09121) at Edinburgh Napier University: Abinas Sigdel, Prabhsimran Singh and Prathana Gautam.

## How to play

Enemies walk in from every edge of the screen towards your base, each carrying a word. Type the word to destroy the enemy. A destroyed enemy leaves a field of debris, and then you steer your ship with the arrow keys to dodge it. How fast you type a word decides how fast the debris comes at you. Survive the waves and protect your base.

## Controls

| Action | Keyboard (default) | Controller (Xbox-style) |
| --- | --- | --- |
| Type a word | Letter keys | |
| Move the ship | Arrow keys | Left stick or D-pad |
| Move in menus | Up and Down arrows | Left stick or D-pad |
| Confirm | Enter | A |
| Back | Esc | B |
| Pause | Esc | Start |

The keyboard keys can be changed in Settings, then Keys. Pause and Back cannot be given a letter key, because letters are used for typing words. The controller buttons are fixed.

## Settings

Settings, then Graphics, lets you change the resolution, the window mode (windowed, borderless or fullscreen) and the frame limit (30, 60, 120 or unlimited). Choose Apply to use the choices. The game starts borderless at 60 frames per second. Borderless always fills the screen, so the resolution only matters for windowed and fullscreen.

Your choices, your keys and your high score are saved in `%APPDATA%\Wordstrike` (`graphics.cfg`, `keybindings.cfg` and `highscore.txt`).

## Installing the game

Run `Wordstrike-Setup.exe`. If Windows warns about an unknown app, choose More info, then Run anyway. If you cannot install as an administrator, choose "Install for me only". To remove the game, use Uninstall Wordstrike in the Start Menu, or Settings, then Apps.

## Building from source

You need Windows 10 or 11 (64-bit), Git, and Visual Studio 2022 with the "Desktop development with C++" workload, which includes the CMake tools. The exact versions we used are in `docs/libraries.md`.

1. Clone the repository with its submodules (SFML and Box2D are in `lib/`):

   ```
   git clone --recurse-submodules https://github.com/Abinas-13/wordstrike.git
   ```

   If you cloned without `--recurse-submodules`, run `git submodule update --init --recursive`. If you received the project as a zip, `lib/` already contains SFML and Box2D, so you can skip the clone and go straight to step 2.
2. In Visual Studio, choose File, then Open, then Folder, and open the `wordstrike` folder. Visual Studio runs CMake by itself.
3. Choose the **x64-Debug** configuration, then Build, then Build All. The first build compiles SFML and Box2D from source and takes several minutes.
4. Run the game from Visual Studio. The game looks for its `resources` folder next to the exe. If it reports that it cannot load the font, copy the folder there by running this from the repository folder:

   ```
   xcopy resources out\build\x64-Debug\bin\Debug\resources /E /I /Y
   ```

### Building on a Napier laptop

On the managed Napier laptops, start Visual Studio from Apps Anywhere using **Visual Studio Community 2022 C++ cli**, because the plain Community 2022 shortcut does not include the CMake tools. The default CMake generator (Ninja) fails there with an error about `rc.exe`, because of short 8.3 file names. To avoid it, create a file called `CMakeSettings.json` in the repository folder (it is listed in `.gitignore`, so it is never committed) with this content:

```json
{
  "configurations": [
    {
      "name": "x64-Debug",
      "generator": "Visual Studio 17 2022 Win64",
      "configurationType": "Debug",
      "inheritEnvironments": [ "msvc_x64_x64" ],
      "buildRoot": "${projectDir}\\out\\build\\${name}",
      "installRoot": "${projectDir}\\out\\install\\${name}",
      "cmakeCommandArgs": "",
      "buildCommandArgs": "",
      "ctestCommandArgs": ""
    },
    {
      "name": "x64-Release",
      "generator": "Visual Studio 17 2022 Win64",
      "configurationType": "Release",
      "inheritEnvironments": [ "msvc_x64_x64" ],
      "buildRoot": "${projectDir}\\out\\build\\${name}",
      "installRoot": "${projectDir}\\out\\install\\${name}",
      "cmakeCommandArgs": "",
      "buildCommandArgs": "",
      "ctestCommandArgs": ""
    }
  ]
}
```

## Building the installer

The installer is made with Inno Setup (version 7.1.1, from https://jrsoftware.org/isdl.php). On the Napier laptops it can be installed for the current user only, without administrator rights.

1. Build the **x64-Release** configuration in Visual Studio (Build, then Build All).
2. Compile the script from the repository folder:

   ```
   "%LOCALAPPDATA%\Programs\Inno Setup 7\ISCC.exe" installer\wordstrike.iss
   ```

3. The installer is created as `installer\output\Wordstrike-Setup.exe`.

The script packages the Release exe, the SFML and Box2D DLLs, the `resources` folder and the three Microsoft runtime files in `installer\runtime` (`msvcp140.dll`, `vcruntime140.dll` and `vcruntime140_1.dll`), so the game also runs on a computer without Visual Studio.

## Project layout

| Path | What it holds |
| --- | --- |
| `main.cpp` | Starts the game and creates the scenes |
| `scenes.cpp`, `scenes.hpp` | The main menu and the game |
| `menu.hpp` | The main menu, pause menu and game-over menu |
| `player.hpp` | The player's ship |
| `enemy.hpp` | The Enemy base class |
| `drifter.hpp`, `zigzagger.hpp`, `heavy.hpp`, `boss.hpp` | The four enemy types: Drifter, Zig-zagger, Heavy and Boss |
| `debris.hpp` | The Box2D debris field a destroyed enemy leaves behind |
| `sound.hpp` | Sound effects and music |
| `settings_scene.cpp`, `settings_scene.hpp` | The Settings screen (graphics and keys) |
| `input_manager.cpp`, `input_manager.hpp` | Keyboard and controller input, and key remapping |
| `graphics_settings.cpp`, `graphics_settings.hpp` | Resolution, window mode and frame limit |
| `save_manager.cpp`, `save_manager.hpp` | The data folder and the high score |
| `engine/` | The game engine (scenes, entities and components, rendering, physics) |
| `resources/` | Fonts, sounds and music |
| `installer/` | The Inno Setup script and the runtime files |
| `docs/` | Libraries and versions, team profiles and diagrams |
| `website/` | The four-page website, with its images and gameplay video |
| `lib/` | SFML and Box2D (git submodules) |

## Libraries and tools

See `docs/libraries.md` for the libraries, tools and exact versions.

## Credits

- Font: Roboto Mono, designed by Christian Robertson (Apache 2.0).
- Sound effects: Kenney's Digital Audio, Interface Sounds and Sci-Fi Sounds packs (CC0), from kenney.nl.
- Music: "Sci-fi Puzzle In-Game 2" by MintoDog (CC0), from https://opengameart.org/node/180660.
- Engine: the entity-component engine from the lab 8 code of the module (SET09121, Edinburgh Napier University).
- Libraries: SFML 2.6.2 and Box2D v3.1.1. The versions and licences are in `docs/libraries.md`.