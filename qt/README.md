# Apoplexy Qt

This is the separate Qt Widgets implementation, alongside the existing SDL
application in `src/`. Choose Prince of Persia 1 or 2 in the toolbar before
opening a matching `.plv` file. SNES levels are not supported by this Qt
version. Editing is currently focused on PoP1: rooms have a selectable 10×3
tile view with synchronized foreground/modifier byte editing and bundled
pixel-art previews. PoP2 PLV files can be inspected and their bytes edited,
but currently show tile-ID placeholders. Other legacy level formats and full
game-data rendering have not been migrated yet.

## Build

Install CMake, a C++17 compiler, and Qt 6 Widgets development files, then run
from the repository root:

```sh
cmake -S qt -B build/qt
cmake --build build/qt
./build/qt/apoplexy-qt
```

On Windows, the executable is typically `build/qt/apoplexy-qt.exe`.

Run the Qt level-format tests with:

```sh
ctest --test-dir build/qt --output-on-failure
```
