# apoplexy

Apoplexy is a level editor for *Prince of Persia 1* (DOS and SNES) and
*Prince of Persia 2* (DOS).

## Build and run on GNU/Linux

Install the SDL2, SDL2_image, SDL2_ttf, cURL, and libzip development packages.
On Debian-based systems:

```sh
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev \
  libcurl4-openssl-dev libzip-dev
make -C src
./apoplexy
```

The build writes `apoplexy` to the repository root. Run it from that directory
so it can find its resource folders. Windows build instructions are in
[docs/compiling.txt](docs/compiling.txt).

Override build settings when needed, for example:

```sh
make -C src CC=clang CFLAGS="-O2 -std=c99 -Wall -Wextra"
```

Run the SNES byte conversion and PoP1 PLV save/load round-trip tests with:

```sh
make -C src check
```

## Documentation

- [Keyboard shortcuts](docs/keys.txt)
- [Multiplayer setup](docs/multiplayer.txt)
- [Compilation notes](docs/compiling.txt)
- [Changelog](docs/ChangeLog.txt)
- [Credits](docs/credits.txt)

## Rendering

Text textures and texture dimensions are cached during rendering to reduce
repeated SDL work. The caches are internal, require no configuration, and do
not change level data or saved files.

## Source layout

The implementation is organized into subsystem modules under `src/modules/`:

- `app/` — startup and platform checks
- `editor/` — level editing and executable-editing screens
- `formats/` — level loading, saving, format conversion, and SNES byte helpers
- `game/` — runtime state and native compatibility
- `levels/` — room navigation and level operations
- `rendering/` — image, background, tile rendering, and the independently
  compiled SDL texture cache (`cache.c` / `cache.h`)
- `ui/` — window input, maps, text, and utility interfaces

This is C, so these are subsystem modules rather than classes and subclasses.
Most legacy `.inc` modules are included by `src/apoplexy.c` and compiled as one
translation unit to preserve shared global state. The SDL texture cache is
independent and is compiled from its own `.c` file.
