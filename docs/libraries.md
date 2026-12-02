# Libraries and versions

## Tools
| Tool | Version | What we use it for |
|---|---|---|
| C++ | C++17 | The version of the C++ language our code is written in. |
| CMake | 3.24 (bundled with Visual Studio) | Reads CMakeLists.txt and sets up the build for Visual Studio. |
| Visual Studio | 2022 (17.4), compiler MSVC 19.34 | Our editor and compiler, which turns our code into the game program. |
| Windows SDK | 10.0.22000.0 | Windows developer files needed to build a Windows program. |
| Git | 2.50.0 | Tracks every change to the code and shares it with the team through GitHub. |
| Inno Setup | 7.1.1 (jrsoftware.org/isdl.php) | Builds the installer and uninstaller (Wordstrike-Setup.exe) from the script in installer/wordstrike.iss. On the Napier laptops it was installed for the current user only, without administrator rights. |

## Libraries
| Library | Version | Where it comes from | What we use it for |
|---|---|---|---|
| SFML | 2.6.2 | github.com/SFML/SFML (in lib/SFML) | Gives us the window, graphics, audio and keyboard and controller input. |
| Box2D | v3.1.1 | github.com/erincatto/box2d (in lib/box2d) | Physics library linked into our engine (engine/physics.cpp). It also moves the debris that destroyed enemies leave behind (debris.hpp). |
| Microsoft Visual C++ runtime (msvcp140.dll, vcruntime140.dll, vcruntime140_1.dll) | 14.34.31931 (64-bit) | Visual Studio 2022, in its redistributable files folder (copied to installer/runtime) | Files that every program built with Visual Studio needs to run. The installer puts them next to the game so it also runs on a computer without Visual Studio. |
| OpenAL Soft (openal32.dll) | the version bundled with SFML 2.6.2 | openal-soft.org, copied into our build by SFML | The sound system underneath SFML's audio. It has an LGPL licence, and the installer puts openal32.dll next to the game. |

## Media (font, sounds and music)
| Item | Made by and where from | Licence | What we use it for |
|---|---|---|---|
| Roboto Mono Regular (resources/fonts/RobotoMono-Regular.ttf) | Christian Robertson, Google Fonts (fonts.google.com/specimen/Roboto+Mono) | Apache License 2.0 | The font for all text in the game. |
| Sound packs: Digital Audio, Interface Sounds, Sci-Fi Sounds | Kenney (kenney.nl) | CC0 1.0 | The seven sound effects in resources/sounds: typing, wrong key, enemy destroyed, base hit, damage, game over and victory. The licence files are kept in that folder. |
| Sci-fi Puzzle In-Game 2 (saved as resources/music/music.ogg) | MintoDog (opengameart.org/node/180660) | CC0 1.0 | The background music. |

Everything else on screen is drawn by our own code, so the game has no image files.