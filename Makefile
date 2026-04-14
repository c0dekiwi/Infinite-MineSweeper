ASSETS_COMMON= \
	assets/app-icon/app-icon.o

ASSETS_DEBUG=$(ASSETS_COMMON) \
	assets/app-info-debug.o

ASSETS_RELEASE=$(ASSETS_COMMON) \
	assets/app-info.o

FLAGS_DEBUG= -ggdb -DDEBUG -Wall -Wextra -std=c11
FLAGS_RELEASE= -O3 -Wall -Wextra -std=c11 -mwindows

PROGRAM_NAME_DEBUG=minesweeper-debug
PROGRAM_NAME_RELEASE=minesweeper

INCLUDE_PATHS= \
	-Iraylib-5.5/src

LIBS= \
	-L./raylib-5.5/src \
		-lraylib \
	-lopengl32 \
	-lgdi32 \
	-lwinmm

SRCS= \
	main.c \
	game.c \
	game_render.c \
	chunks.c \
	chunk.c \
	cell.c

debug: app-info-debug raylib $(SRCS) minesweeper.h
	gcc $(FLAGS_DEBUG) $(SRCS) -o $(PROGRAM_NAME_DEBUG) $(ASSETS_DEBUG) $(LIBS) $(INCLUDE_PATHS)

release: app-info raylib $(SRCS) minesweeper.h
	gcc $(FLAGS_RELEASE) $(SRCS) -o $(PROGRAM_NAME_RELEASE) $(ASSETS_RELEASE) $(LIBS) $(INCLUDE_PATHS)

all: app-info-debug app-info raylib $(SRCS) minesweeper.h
	$(MAKE) debug
	$(MAKE) release

raylib: raylib-5.5/src/libraylib.a
	make -s -C raylib-5.5/src

app-info: icon
	windres -i assets/app-info.rc -o assets/app-info.o

app-info-debug: icon
	windres -i assets/app-info-debug.rc -o assets/app-info-debug.o

icon:
	windres -i assets/app-icon/app-icon.rc -o assets/app-icon/app-icon.o
