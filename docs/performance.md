# Performance analysis

Written by Prabhsimran Singh (40806595), 2 December 2026.

The brief asks for the game to run at 1080p and 60 frames per second (FPS) on a reasonable machine. This page shows how we measured that, what we found, and what the numbers mean.

## Short summary

- At 1920x1080 in a Release build, the game holds the 60 FPS limit: **59.9 FPS on average** with up to 60 enemies and 64 debris pieces on screen.
- With the frame limit removed, the same tests run at **4333 FPS and 2770 FPS**. The game needs under 0.4 ms of work per frame, while 60 FPS allows 16.7 ms.
- The version from before the frame limit change ran at only **51 to 52 FPS** in the same tests. Its main loop slept for 17 ms on every frame, so it could not reach 60 FPS.

## Test machine and settings

| Item | Value |
|---|---|
| Processor | 12th Gen Intel Core i5-1245U (10 cores, 12 threads) |
| Graphics | Intel UHD Graphics (built into the processor, no separate graphics card) |
| Memory | 16 GB |
| System | Windows 11 Enterprise (a university PC) |
| Build | CMake configuration x64-Release (the optimised build), started without a debugger (Ctrl+F5) |
| Resolution | 1920x1080. Borderless window for the current version; the old version only had a normal window. |

This is a modest laptop-class machine, so we consider it a reasonable specification for the target.

## Method

**Measuring code.** We added a small counter (`perf_counter.hpp`, plus about 40 lines in `scenes.cpp`). It shows the live FPS and frame time in the top left corner of the game, and it runs two repeatable load tests. This code lives only on two separate branches and is never merged into `main`, so the finished game contains no measuring code.

**The two tests.** Each test uses the enemy mix of wave 8 (Drifters, Zig-zaggers and Heavies).

| Key | Name | Load |
|---|---|---|
| F9 | 50 things | 30 enemies and 20 debris pieces |
| F10 | Heavy | 60 enemies and 64 debris pieces (the whole debris pool) |

During a test the counter keeps the enemy count constant by spawning a new enemy whenever one is gone, releases a burst of debris every 3.5 seconds (the length of the dodge phase), and keeps the base at full health so the test never ends early. For comparison, the last real wave spawns 13 enemies in total, so at most 13 are on screen at once.

**Measuring.** A test lasts 61 seconds. The first second is thrown away so that the game can settle. For the following 60 seconds the counter records the time of every single frame. From those it works out:

- **Average FPS**: how many frames were drawn per second on average.
- **1% low**: the average FPS of the slowest 1% of frames. It shows how bad the stutters are.
- **Worst frame**: the single slowest frame, in milliseconds. At 60 FPS a frame should take at most 16.7 ms.

The tester did not touch the keyboard or mouse during a test, and other programs were closed. Each finished result is also appended to a text file, `perf_results.txt`. The raw lines are at the end of this page.

## Results: current version

Measured on branch `perf/frame-times`, commit `05f8bda`, which sits on top of `main` at commit `bc5a31c`.

| Test | Frame limit | Frames | Average FPS | Average frame | 1% low | Worst frame |
|---|---|---|---|---|---|---|
| 50 things | 60 FPS | 3595 | 59.9 | 16.69 ms | 56.1 FPS | 18.4 ms |
| Heavy (run 1) | 60 FPS | 3594 | 59.9 | 16.70 ms | 56.3 FPS | 18.1 ms |
| Heavy (run 2) | 60 FPS | 3594 | 59.9 | 16.69 ms | 55.9 FPS | 20.1 ms |
| 50 things | Unlimited | 260029 | 4333.5 | 0.23 ms | 1539.9 FPS | 3.1 ms |
| Heavy | Unlimited | 166187 | 2769.7 | 0.36 ms | 1121.3 FPS | 2.9 ms |

## Results: version before the frame limit change

Measured on branch `perf/frame-times-before`, commit `2ba073b`, which sits on top of `main` at commit `eca871e` (the merge of the debris pull request). It has the same enemies and debris, but the old main loop.

| Test | Frames | Average FPS | Average frame | 1% low | Worst frame |
|---|---|---|---|---|---|
| 50 things | 3140 | 52.3 | 19.11 ms | 45.9 FPS | 23.2 ms |
| Heavy | 3059 | 51.0 | 19.62 ms | 44.7 FPS | 23.8 ms |

## What the numbers show

**The game holds 60 FPS.** With the 60 FPS limit, both tests average 59.9 FPS. A 60 second test at 60 FPS should contain about 3600 frames, and we recorded 3594 and 3595.

**There is a very large safety margin.** With the limit removed, a frame takes only 0.23 ms (50 things) or 0.36 ms (heavy) on average. A 60 FPS frame allows 16.7 ms, so the game has about 72 times and 46 times more time than it needs. The slowest single frame with no limit was 3.1 ms. So the work our code does never comes close to the 16.7 ms budget, even on integrated graphics.

**Why the 1% low is about 56 FPS under the limit.** A few frames under the limit take 18 to 20 ms. Because no frame took longer than 3.1 ms without the limit, these slower frames are most likely caused by the frame limiter waiting slightly too long and by other programs on the PC, not by the game's own work.

**The old version could not reach 60 FPS.** The old main loop called `sf::sleep(sf::seconds(time_step))` once per frame, with `time_step` set to 0.017 seconds. This waits at least 17 ms every frame on top of the real work. We measured an average frame of 19.1 to 19.6 ms, which is 51 to 52 FPS. Since the game itself needs only 0.2 to 0.4 ms per frame (see the unlimited results), almost the whole frame was spent waiting. The new frame limit setting (default 60) replaced this fixed sleep, and the same tests now average 59.9 FPS.

## Limits of this analysis

- All numbers come from one machine with integrated graphics. A faster machine should do better, but we have not measured one.
- Each test configuration was run once, except the heavy test at the 60 FPS limit, which was run twice and gave nearly the same result.
- The tests are artificial loads made to be harder than the real game, not a recording of a real play session.
- We measured only the Release build. A Debug build is slower and is not what we hand in.
- The old version was measured in its normal (non-borderless) window, because that was the only mode it had.

## How to repeat the measurements

1. Check out branch `perf/frame-times` (or `perf/frame-times-before` for the old version).
2. In Visual Studio, choose the `x64-Release` configuration and run Build All.
3. Start `ai_movement.exe` with Ctrl+F5, click Play, press F9 or F10, and do not touch anything for one minute.
4. Read the result on screen, or in `perf_results.txt` next to the program (`out\build\x64-Release\bin`).

## Raw output

The lines below are copied unchanged from `perf_results.txt`, in the order the tests were run. The first five are the current version, the last two the old version.

```
Release | 50 things | 30 enemies + 20 debris | 3595 frames | avg 59.9 FPS (16.69 ms) | 1% low 56.1 FPS | worst 18.4 ms
Release | heavy | 60 enemies + 64 debris | 3594 frames | avg 59.9 FPS (16.70 ms) | 1% low 56.3 FPS | worst 18.1 ms
Release | heavy | 60 enemies + 64 debris | 3594 frames | avg 59.9 FPS (16.69 ms) | 1% low 55.9 FPS | worst 20.1 ms
Release | 50 things | 30 enemies + 20 debris | 260029 frames | avg 4333.5 FPS (0.23 ms) | 1% low 1539.9 FPS | worst 3.1 ms
Release | heavy | 60 enemies + 64 debris | 166187 frames | avg 2769.7 FPS (0.36 ms) | 1% low 1121.3 FPS | worst 2.9 ms
Release | 50 things | 30 enemies + 20 debris | 3140 frames | avg 52.3 FPS (19.11 ms) | 1% low 45.9 FPS | worst 23.2 ms
Release | heavy | 60 enemies + 64 debris | 3059 frames | avg 51.0 FPS (19.62 ms) | 1% low 44.7 FPS | worst 23.8 ms
```
