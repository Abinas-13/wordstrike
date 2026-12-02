# Abinas Sigdel (40805871)

## My role

- I look after the core gameplay, the menus and the merge and release process, working with Prathana Gautam and Prabhsimran Singh.

## What I am responsible for

- Game states and flow: main menu, play, pause, game over and victory
- Typing, waves, scoring and the base the enemies attack
- Dodge mode (the debris-dodging phase after a wave)
- Menus for keyboard, mouse and controller, including the Settings button
- Connecting the input manager to the menus and the game
- Showing the best score in the game and calling the SaveManager to load and save it. (The SaveManager itself, which reads and writes highscore.txt, is Prathana's.)
- Sound effects and background music (CC0 assets, credited in the report and docs/libraries.md)
- Reviewing and merging pull requests, and the final release build
- The introduction and the "changes from the GDD" section of the group report

## How I work with the team

- I look after scenes.cpp, scenes.hpp, menu.hpp and the engine files (engine/game_system.*), so teammates ask me before changing them.
- I use one branch per feature, never commit straight to main, and open a pull request for someone else to approve.
- Prathana reviews my pull requests, and I review Prabhsimran's (and some of Prathana's).