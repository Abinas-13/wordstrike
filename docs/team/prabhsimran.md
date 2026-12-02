# Prabhsimran Singh (40806595)

## My role

I am one of three team members on Wordstrike, working with Abinas Sigdel and Prathana Gautam. My part covers the enemies, the debris physics, and the design and performance evidence side of the game.

## What I am responsible for

- The four enemy types: Drifter, Zig-zagger, Heavy and Boss, built on one Enemy base class and a factory
- Debris physics with Box2D (drag and bouncing) and an object pool
- State diagrams for each enemy, and sequence diagrams
- Performance evidence: frame times and FPS measurements
- The software design section of the group report
- Reviewing teammates' pull requests by running and testing them

## How I work with the team

- I put each enemy in its own header file (for example drifter.hpp and heavy.hpp), and the debris in debris.hpp, instead of editing existing files where I can.
- Abinas looks after scenes.cpp and the engine files (engine/game_system.*). I keep my changes in scenes.cpp small, such as adding a new enemy type, and I do not edit the engine files.
- I use one branch per feature, never commit straight to main, and open a pull request for someone else to approve. Pull requests are merged with "Create a merge commit".
- I run the game and test a teammate's pull request before I approve it.