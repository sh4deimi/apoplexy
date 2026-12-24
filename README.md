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
