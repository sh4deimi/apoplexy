# SPDX-License-Identifier: GPL-3.0-or-later
# Makefile for apoplexy 3.18 by The apoplexy Team (see credits.txt)
#
# cppcheck --language=c --std=c99 --verbose apoplexy.c
# Also try the line below with clang instead of gcc.
#
MODULES = \
	modules/app/application.inc \
	modules/editor/editing_dialogs.inc \
	modules/editor/exe_editor.inc \
	modules/formats/load.inc \
	modules/formats/save_assets.inc \
	modules/game/runtime_native.inc \
	modules/levels/level_actions.inc \
	modules/levels/room_navigation.inc \
	modules/rendering/background_tiles.inc \
	modules/rendering/image_display.inc \
	modules/ui/map_text_tools.inc \
	modules/ui/window_input.inc

all: ../apoplexy

../apoplexy: apoplexy.c rendering/cache.c rendering/cache.h $(MODULES)
	gcc -O2 -Wno-unused-result -std=c99 -g -pedantic -Wall -Wextra -Wshadow -Wpointer-arith -Wcast-qual -Wstrict-prototypes -Wmissing-prototypes apoplexy.c rendering/cache.c -o ../apoplexy `sdl2-config --cflags --libs` -lSDL2_ttf -lSDL2_image -lm -lcurl -lzip -Wno-format-truncation -Wno-stringop-overflow

.PHONY: all
