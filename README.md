# monster-reborn

Yu-Gi-Oh! Power of Chaos: The Legend Reborn on every platform. Native Linux runs today, web and more are on the way.

This repo has no game code or assets. You need your own copy of the game.

## How it works

It's not Wine. The launcher loads the game's original `Yugi Reborn - Normal.exe` and answers every Windows call it makes with code written for this port: files, memory, threads, registry, DirectDraw, DirectSound, DirectInput and Arial text (drawn with Liberation Sans, which has identical letter widths). Picture, sound and input go through SDL2.

- `core/` is the 32-bit game core: a PE loader plus the Win32/DirectX shims (kernel32, user32, gdi32, ddraw, dsound, dinput).
- `frontend/` is the native 64-bit SDL2 launcher. It runs the core as a child process and swaps frames, audio and input with it over shared memory. The core is embedded in the launcher, so the build is a single file.
- `tools/mege_extract.py` unpacks `Mege.dat` (the game's `KCEJYUGI` archive).

## Build (Arch Linux)

Enable multilib, then:

```sh
sudo pacman -S --needed base-devel sdl2 lib32-glibc lib32-gcc-libs ttf-liberation
make FONT_DIR=/usr/share/fonts/liberation
```

The result is `build/yugioh-legend-reborn`.

## Run

Put the game folder (the one with `Mege.dat`) next to the binary as `game`, or pass its path:

```sh
./build/yugioh-legend-reborn /path/to/game-folder
```

- Mouse does everything, F11 or Alt+Enter toggles fullscreen.
- Faster animations (the old "Fast" shortcut): `./yugioh-legend-reborn -- -speedy`
- Saves go to `<game>/_drive_c/Yu-Gi-Oh! Power of Chaos Common/system.dat`, the deck to `<game>/deck.ydc`, settings to `<game>/registry.txt`.
- If something breaks, check `<game>/last-run.log`, or get a full trace with `YGO_TRACE=1 ./yugioh-legend-reborn 2> trace.log`.

## Decomp and tests

`decomp/` holds C versions of original functions. Each one is defined with `GAME_FN(address, convention, return type, name, (args))` and the loader patches a jump over the original at startup, so the game always runs and decompiled code replaces the original one function at a time. `python3 tools/progress.py` prints how far along it is.

Correctness is checked by replay. With `YGO_DET=1` the core runs deterministically: a virtual clock, one game thread at a time, a fixed-address heap and fixed thread stacks. The same input script always produces the same frames, game memory, heap and audio, and `YGO_STATE_TRACE=file` writes a hash of all of them for every presented frame.

```sh
make build/ygocore
tools/test/run_suite.sh GAME_DIR tests/suite.txt build/out                      # original vs decompiled, traces must match
tools/test/run_suite.sh -m coverage -c re/ghidra/blocks.tsv GAME_DIR tests/sweep.txt build/cov
python3 tools/test/coverage_report.py re/ghidra build/cov/coverage_hits.txt build/cov/functions.tsv
```

`YGO_HOOKS=none|only:addr,..|skip:addr,..` picks which decompiled functions get installed, for bisecting a failure. `re/ghidra/` is the Ghidra 12.1.4 export (functions, basic blocks, calls, raw decompilation) and `tools/orb/` has the jobs that run the export and big test sweeps on Amp orbs.

## Not supported yet

- 2-player LAN duels (needs DirectPlay)
- Video playback (the game ships no videos, so nothing is missing)
