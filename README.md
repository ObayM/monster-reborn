# monster-reborn

*Yu-Gi-Oh! Power of Chaos: The Legend Reborn* running natively on Linux and in the browser, alongside a deterministic replay-verified decompilation.

**[Play in your browser → duel.obayy.dev](https://duel.obayy.dev/)**

<p align="center">
  <img src="docs/screenshots/duel.png" alt="Active duel running in monster-reborn" width="49%">
  <img src="docs/screenshots/menu.png" alt="Main menu running in monster-reborn" width="49%">
</p>

## How it works

This isn't Wine. A small 32-bit loader maps the original `Yugi Reborn - Normal.exe` at its fixed PE base address, sets up a Windows TEB in `%fs`, and answers every Win32 and DirectX call itself (files, threads, registry, DirectDraw, DirectSound software mixer, DirectInput, GDI TrueType text via `stb_truetype` and Liberation Sans).

- `core/` is the 32-bit game core: PE loader, Win32/DirectX shims, deterministic runtime, and an x86 interpreter for WebAssembly.
- `frontend/` is the 64-bit SDL2 launcher. It embeds the stripped static 32-bit core so the native build ships as a single executable.
- `decomp/` is the game itself in readable C, patched over the original functions at startup ([what's where](#decomp)). Currently at **5,526 / 5,550 functions (99.6%)** and **99.93% of game code bytes**. The other 24 are small pieces of Microsoft's C library that were assembly to begin with (exception handling mostly) or a single `ret` with no room for a jump, listed in `re/not_c.tsv`.
- `tools/aot/` translates the original x86 functions into C mechanically. The web build needed it for speed until everything was decompiled, now it's only for comparing against the original there (`make aot`, then build with `AOT=1`).
- `web/` is the Emscripten browser build (canvas renderer, AudioWorklet output, lazy HTTP range-fetching for `Mege.dat`, IndexedDB save sync with export/import, and touch right-click support).

## Build and run (Linux)

You'll need the *Yu-Gi-Oh! Power of Chaos: The Legend Reborn* game folder (the one with `Mege.dat` and `Yugi Reborn - Normal.exe`, SHA-256 `2316127757ce832387e4278fafe4acfa5fe2beb363e77d0bfe74dc47b827edab`).

Prebuilt `x86_64` binaries are attached to [GitHub Releases](../../releases) (requires only `SDL2` installed on the system). To build from source:

**Arch Linux** (with `multilib` enabled):

```sh
sudo pacman -S --needed base-devel sdl2 lib32-glibc lib32-gcc-libs ttf-liberation
make -j$(nproc)
```

**Debian / Ubuntu:**

```sh
sudo apt install build-essential gcc-multilib libsdl2-dev fonts-liberation
make -j$(nproc)
```

**Fedora:**

```sh
sudo dnf install gcc glibc-devel.i686 libgcc.i686 make SDL2-devel liberation-sans-fonts
make -j$(nproc)
```

Run it by pointing at your game folder (or place the folder next to the binary as `game/`):

```sh
./build/yugioh-legend-reborn /path/to/game-folder
```

You can also pass game flags after `--` (for example `./build/yugioh-legend-reborn /path/to/game-folder -- -speedy`).

The mouse handles everything, and `F11` or `Alt+Enter` toggles fullscreen. Saves and registry state stay inside the game folder. If something goes wrong, check `<game>/last-run.log`.

## Web build

The browser build uses [Emscripten](https://emscripten.org/) (`emcc` with Clang 19+ for C23 `#embed`) and `SharedArrayBuffer` (pthreads), so it must be served with `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp`.

```sh
# compile web build into build/web/
make web -j$(nproc)

# package game data and build output into an output directory
GAME=/path/to/game-folder OUT=build/site tools/web/deploy.sh build/web

# serve locally with COOP/COEP and byte-range headers
python3 tools/web/serve.py build/site 8080
```

Then open `http://127.0.0.1:8080`. The launcher supports fast mode, bundled deck selection, mute/fullscreen controls, touch right-click on mobile, and IndexedDB save export/import.

## Decomp

The game's code is in folders by what it's about:

| Folder | What's in it |
| --- | --- |
| `decomp/duel/` | the rules: turns, chains, battles, summons, events. `effects/` has what the single cards do |
| `decomp/cards/` | card data, saved decks and the player's collection |
| `decomp/cpu/` | the opponent's decisions |
| `decomp/net/` | LAN duels |
| `decomp/scenes/` | title menu, deck building, card album, LAN screen, prizes, endings |
| `decomp/view/` | how a duel looks: field, cards, effects, animations, the tutorial |
| `decomp/ui/` | buttons, windows, dialogs, lists, text |
| `decomp/engine/` | files, pictures, sound, music, movies, input, DirectX |
| `decomp/std/`, `decomp/crt/` | the C++ and C libraries that were compiled into the game |
| `decomp/types/` | the structs and enums all of them share, one header per topic |

A function is declared with `GAME_FN(address, convention, return_type, name, (args))`. At startup the loader patches a jump over the original entry point, so C and original code can be mixed freely. `CALL(Name, ...)` calls another function of the game, `CALL_THIS`/`VCALL` go through a pointer or an object's table, `ADDR(Name)` is where a global is. `python3 tools/progress.py` shows the current progress. The names of functions and globals are in `re/names.tsv`: change or add one there and `python3 tools/decomp/names.py` puts it into the sources.

Cleaning up a function shouldn't change what it does, and `tools/decomp/same.py` proves that it doesn't. It compiles both versions of every function that differs and compares the machine code, then the optimized LLVM code in a normal form, then every path through both:

```sh
git worktree add ../before main && python3 tools/decomp/same.py ../before .
```

Correctness is verified by deterministic replay. Under `YGO_DET=1`, the core runs with a virtual clock, cooperative single-thread scheduling, and fixed heap/stack layouts, so the same input script produces identical frames, memory, and audio on every run. `YGO_STATE_TRACE=file` hashes them per frame, and every decompiled function must reproduce the original binary's trace byte-for-byte.

```sh
GAME=/path/to/game-folder tools/decomp/refs.sh        # record reference traces once
GAME=/path/to/game-folder tools/decomp/verify.sh ADDR # verify one function against references
GAME=/path/to/game-folder tools/decomp/gate.sh        # verify all functions together across the suite
GAME=/path/to/game-folder tools/decomp/newgames.sh 1 20   # 20 random duels nobody recorded, original against C
GAME=/path/to/game-folder tools/decomp/langames.sh 1 5    # the same over the LAN mode, two copies playing each other
```

Replays only reach the code the game happens to run, so there are two more checks. The first runs a function next to the original in a made-up world, with every call faked, and keeps changing the values until each branch has gone both ways. The second plays the replays on the web build and compares every frame with the original.

```sh
tools/decomp/fakeworld/judge.sh "/path/to/Yugi Reborn - Normal.exe" 5c7673   # some functions, or all of them without addresses
make build/node/ygo.js && GAME=/path/to/game-folder tools/test/webreplay.sh   # needs the traces from refs.sh
```

`YGO_HOOKS=none|only:addr,..|skip:addr,..` controls which decompiled functions are hooked, which makes bisecting regressions straightforward (`tools/decomp/bisect.sh`).

## Not yet

- 2-player LAN duels between two computers. Two copies on the same one can already find each other, start one with `YGO_LINK=host:/tmp/link` and the other with `YGO_LINK=join:/tmp/link` (`core/dplay.c` stands in for DirectPlay)

## License

MIT. See [LICENSE](LICENSE).

Third-party files bundled in this repo:
- `third_party/stb_*.h` (MIT / Public Domain)
- `web/inter.woff2` (SIL Open Font License 1.1)
