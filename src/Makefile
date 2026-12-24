# SPDX-License-Identifier: GPL-3.0-or-later
# Makefile for apoplexy 3.18 by The apoplexy Team (see credits.txt)
#
# cppcheck --language=c --std=c99 --verbose apoplexy.c
# Also try the line below with clang instead of gcc.
#
CC ?= gcc
CFLAGS ?= -O2 -Wno-unused-result -std=c99 -g -pedantic -Wall -Wextra \
	-Wshadow -Wpointer-arith -Wcast-qual -Wstrict-prototypes \
	-Wmissing-prototypes -Wno-format-truncation -Wno-stringop-overflow
SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS := $(shell sdl2-config --libs)
LDLIBS ?= -lSDL2_ttf -lSDL2_image -lm -lcurl -lzip

SOURCES = apoplexy.c rendering/cache.c formats/snes_bytes.c
HEADERS = rendering/cache.h formats/snes_bytes.h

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

../apoplexy: $(SOURCES) $(HEADERS) $(MODULES)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SDL_CFLAGS) $(SOURCES) -o $@ \
		$(LDFLAGS) $(SDL_LIBS) $(LDLIBS)

check:
	@set -eu; \
	test_binary=$$(mktemp); \
	trap 'rm -f "$$test_binary"' EXIT; \
	$(CC) $(CPPFLAGS) $(CFLAGS) tests/test_snes_bytes.c \
		formats/snes_bytes.c -o "$$test_binary"; \
	"$$test_binary"

.PHONY: all check
