# monster-reborn

Yu-Gi-Oh! Power of Chaos: The Legend Reborn, running natively on Linux and in the browser, plus a decomp of the game verified by replay.

No game code or assets live here. Bring your own copy of the game.

## How it works

It isn't Wine. A small loader runs the original `Yugi Reborn - Normal.exe` and answers every Windows call itself (files, threads, registry, DirectDraw, DirectSound, DirectInput, text). SDL2 handles picture, sound and input.

- `core/` is the 32-bit game core: PE loader plus the Win32/DirectX shims
- `frontend/` is the 64-bit SDL2 launcher, with the core embedded so the build is one file
- `decomp/` is C rewrites of the game's functions, hooked over the originals one at a time
- `web/` is the browser build (emscripten, with the game code translated ahead of time by `make aot`)

## Build and run (Arch)

Enable multilib, then:

```sh
sudo pacman -S --needed base-devel sdl2 lib32-glibc lib32-gcc-libs ttf-liberation
make FONT_DIR=/usr/share/fonts/liberation
./build/yugioh-legend-reborn /path/to/game-folder   # the folder with Mege.dat
```

The mouse does everything, and F11 or Alt+Enter toggles fullscreen. Saves and settings stay in the game folder. If something breaks, look at `<game>/last-run.log`.

## Decomp

Each decompiled function is a `GAME_FN(address, convention, return type, name, (args))`. At startup the loader patches a jump over the original, so the game always runs and the C slowly takes over. `python3 tools/progress.py` shows how far along it is.

Correctness is checked by replay. With `YGO_DET=1` the core is fully deterministic (virtual clock, one thread at a time, fixed heap and stacks), so the same input script gives the same frames, memory and audio every time. `YGO_STATE_TRACE=file` hashes them per frame, and any decompiled function has to reproduce the original's trace exactly.

```sh
tools/decomp/verify.sh ADDR    # one function alone against the reference runs
tools/decomp/gate.sh           # every function at once, all test cases
```

`YGO_HOOKS=none|only:addr,..|skip:addr,..` picks which functions get hooked, which is handy for bisecting.

## Not yet

- 2-player LAN duels (needs DirectPlay)
