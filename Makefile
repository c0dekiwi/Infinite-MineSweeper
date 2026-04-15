.DEFAULT_GOAL:=all

ASSETS_COMMON= \
	assets/app-icon/app-icon.o

ASSETS_DEBUG=$(ASSETS_COMMON) \
	assets/app-info-debug.o

ASSETS_RELEASE=$(ASSETS_COMMON) \
	assets/app-info.o

CFLAGS=-Wall -Wextra -std=c11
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
	chunks.c \
	chunk.c \
	cell.c

#TODO: link libs for target linux
ifeq ($(OS),Windows_NT)
	LIBS += -lopengl32 -lgdi32 -lwinmm
	RFLAGS += -mwindows
	CFLAGS += -D TARGET_WIN32
else
	UNAME_S := $(shell uname -s)
	ifeq ($(UNAME_S),Linux)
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

$(DPROGRAM_NAME): raylib app-info-debug $(SRCS) minesweeper.h
	$(CC) $(DFLAGS) $(SRCS) -o $(DPROGRAM_NAME) $(ASSETS_DEBUG) $(LIBS) $(INCLUDE_PATHS)
$(RPROGRAM_NAME): raylib app-info $(SRCS) minesweeper.h
	$(CC) $(RFLAGS) $(SRCS) -o $(RPROGRAM_NAME) $(ASSETS_RELEASE) $(LIBS) $(INCLUDE_PATHS)

debug: $(DPROGRAM_NAME)

release: $(RPROGRAM_NAME)

raylib:
	make -s -C raylib-5.5/src

#TODO: Port the compilation of the app icon and info to work on MacOS and Linux
app-info: icon
	windres -i assets/app-info.rc -o assets/app-info.o

app-info-debug: icon
	windres -i assets/app-info-debug.rc -o assets/app-info-debug.o

icon:
	windres -i assets/app-icon/app-icon.rc -o assets/app-icon/app-icon.o

all: debug release