# apoplexy

Apoplexy is a level editor for *Prince of Persia 1* (DOS and SNES) and
*Prince of Persia 2* (DOS).

## Project and maintenance

Apoplexy was originally created by **Norbert de Jonge**, who is credited as
the sole author through v3.18 in [docs/credits.md](docs/credits.md).

I am working to keep this codebase alive, buildable, and usable while
preserving its existing editing features and level formats. Maintenance and
refactoring are incremental; contributions and attribution are recorded in
the credits file. Maintainer: **sh4deimi (Aniello Barletta)**.

The project is licensed under GPL-3.0-or-later; see [LICENSE](LICENSE).
Some bundled fonts, sounds, images, and third-party tools have separate
licenses or attribution. See [docs/README.md](docs/README.md) and the
relevant bundled documentation before redistributing those files.

## Build on GNU/Linux

Install the development libraries:

```sh
sudo apt install build-essential libsdl2-dev libsdl2-image-dev \
  libsdl2-ttf-dev libcurl4-openssl-dev libzip-dev
```

Build from the repository root:

```sh
make -C src
```

The executable is written to the repository root. Run it from there so its
relative resource paths resolve:

```sh
./apoplexy
```

Compiler and linker settings can be overridden, for example:

```sh
make -C src CC=clang
```

Run the available binary-format and PLV save/load tests with:

```sh
make -C src check
```

Remove the generated executable with:

```sh
make -C src clean
```

See [docs/compiling.md](docs/compiling.md) for the legacy 32-bit Windows
build instructions.

## Runtime files

Apoplexy loads its images, sounds, and fonts from `png/`, `wav/`, and `ttf/`.
To edit a game, provide the corresponding game data in `prince/` (PoP1 DOS),
`prince2/` (PoP2 DOS), or `snes/` (PoP1 SNES). These directories contain
placeholder files so they remain present in source checkouts. Game data is
not included; see [docs/README.md](docs/README.md) for usage notes.

Do not remove bundled resource or emulator directories solely because they
are not source code: the application and its supported runtime workflows use
them, and some carry separate licensing or attribution requirements.

## Source layout

- `src/modules/app/` — application startup and platform checks
- `src/modules/editor/` — editing actions and screens
- `src/modules/formats/` — level loading and saving
- `src/modules/game/` — runtime state and native compatibility
- `src/modules/levels/` — room navigation and level operations
- `src/modules/rendering/` — drawing and the SDL texture cache
- `src/modules/ui/` — windows, input, maps, and text interfaces

Most legacy modules are included by `src/apoplexy.c` as one translation unit
to preserve shared global state. The SDL texture cache and SNES byte helpers
are separate C modules.

## Qt version

An independent Qt Widgets implementation is being developed in [`qt/`](qt/).
It offers PoP1/PoP2 game selection and opens matching `.plv` levels; Qt editing
is currently focused on PoP1 with a pixel-art room preview. SNES level support
is not included in the Qt version. The existing SDL implementation remains the
full-featured version while additional editing features and formats are
migrated. See [qt/README.md](qt/README.md) for build instructions.

## Documentation

- [Keyboard shortcuts](docs/keys.md)
- [Multiplayer setup](docs/multiplayer.md)
- [Compilation notes](docs/compiling.md)
- [Changelog](docs/ChangeLog.md)
- [Credits](docs/credits.md)
