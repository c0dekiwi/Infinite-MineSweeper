.DEFAULT_GOAL:=all

ASSETS_COMMON=
ASSETS_DEBUG=$(ASSETS_COMMON)
ASSETS_RELEASE=$(ASSETS_COMMON)

APP_ICON=
APP_INFO_RELEASE=
APP_INFO_DEBUG=

CFLAGS=-Wall -Wextra -Werror -std=c11
RFLAGS=$(CFLAGS) -O3
DFLAGS=$(CFLAGS) -ggdb -D DEBUG

RPROGRAM_NAME=minesweeper
DPROGRAM_NAME=$(RPROGRAM_NAME)-debug

INCLUDE_PATHS=-Iraylib-5.5/src

LIBS=-L./raylib-5.5/src -lraylib

SRCS= \
	main.c \
	game.c \
	game_render.c \
	menu_render_common.c \
	game_main_menu.c \
	chunks.c \
	chunk.c \
	cell.c \
	save.c

#TODO: link libs for target linux
ifeq ($(OS),Windows_NT)
	LIBS += -lopengl32 -lgdi32 -lwinmm
	RFLAGS += -mwindows
	CFLAGS += -D TARGET_WIN32

	ASSETS_COMMON += assets/app-icon/app-icon.o
	ASSETS_DEBUG += assets/app-info-debug.o
	ASSETS_RELEASE += assets/app-info.o

	APP_ICON += win-icon
	APP_INFO_RELEASE += win-app-info-release
	APP_INFO_DEBUG += win-app-info-debug
else
	UNAME_S := $(shell uname -s)
	ifeq ($(UNAME_S),Linux)
		LIBS += -lm
		CFLAGS += -D TARGET_LINUX
	endif
	ifeq ($(UNAME_S),Darwin)
		LIBS += \
			-framework CoreVideo \
			-framework IOKit \
			-framework Cocoa \
			-framework GLUT \
			-framework OpenGL
		CFLAGS += -D TARGET_OSX
	endif
endif

$(DPROGRAM_NAME): raylib $(APP_INFO_DEBUG) $(SRCS) minesweeper.h
	$(CC) $(DFLAGS) $(SRCS) -o $(DPROGRAM_NAME) $(ASSETS_DEBUG) $(LIBS) $(INCLUDE_PATHS)
$(RPROGRAM_NAME): raylib $(APP_INFO_RELEASE) $(SRCS) minesweeper.h
	$(CC) $(RFLAGS) $(SRCS) -o $(RPROGRAM_NAME) $(ASSETS_RELEASE) $(LIBS) $(INCLUDE_PATHS)

debug: $(DPROGRAM_NAME)

release: $(RPROGRAM_NAME)

raylib:
	make -s -C raylib-5.5/src

#TODO: Port the compilation of the app icon and info to work on MacOS and Linux
win-app-info-release: win-icon
	windres -i assets/app-info.rc -o assets/app-info.o

win-app-info-debug: win-icon
	windres -i assets/app-info-debug.rc -o assets/app-info-debug.o

win-icon:
	windres -i assets/app-icon/app-icon.rc -o assets/app-icon/app-icon.o

all: debug release