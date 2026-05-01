#ifndef ___MINESWEEPER_h___
#define ___MINESWEEPER_h___

// #define DEBUG

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <assert.h>
#include <math.h>

#include "raylib.h"

#define ERROR_MESSAGE_LINE(message, line) "["__FILE__":"#line"] "message
#define ERROR_MESSAGE(message) ERROR_MESSAGE_LINE(message, __LINE__)

#define   ceil(f) (double)((long long)(f)+1)
#define  ceilf(f)  (float)((long long)(f)+1)
#define  floor(f) (double)((long long)(f))
#define floorf(f)  (float)((long long)(f))

#define WINDOW_WIDTH  1920
#define WINDOW_HEIGHT 1280

#define CHUNK_NEIGHBOR_EAST       1
#define CHUNK_NEIGHBOR_WEST       2
#define CHUNK_NEIGHBOR_NORTH      3
#define CHUNK_NEIGHBOR_NORTH_EAST CHUNK_NEIGHBOR_NORTH + CHUNK_NEIGHBOR_EAST
#define CHUNK_NEIGHBOR_NORTH_WEST CHUNK_NEIGHBOR_NORTH + CHUNK_NEIGHBOR_WEST
#define CHUNK_NEIGHBOR_SOUTH      6
#define CHUNK_NEIGHBOR_SOUTH_EAST CHUNK_NEIGHBOR_SOUTH + CHUNK_NEIGHBOR_EAST
#define CHUNK_NEIGHBOR_SOUTH_WEST CHUNK_NEIGHBOR_SOUTH + CHUNK_NEIGHBOR_WEST

#define CHUNK_SIZE 8

typedef enum   Cell      Cell;
typedef enum   GameState GameState;
typedef struct Chunk     Chunk;
typedef struct Chunks    Chunks;
typedef struct Game      Game;

// GOTO: game.c
void game_init                     (Game *game);
void game_close                    (Game *game);
void game_reset                    (Game *game);
void game_update                   (Game *game, float delta_time);

void game_control_global           (Game *game, float delta_time);
void game_control_gameplay         (Game *game, float delta_time);
void game_control_game_lost        (Game *game, float delta_time);

// GOTO: game_render.c
#ifdef DEBUG
    void game_render_debug_hud     (Game *game, float delta_time);
#else  // DEBUG
    #define game_render_debug_hud(...)
#endif // DEBUG
void game_render_running           (Game *game);
void game_render_game_lost         (Game *game);

void game_main_menu                (Game *game);

// GOTO: chunks.c
Chunk *chunks_get_chunk            (Chunks *chunks, int32_t x, int32_t y);
Chunk *chunks_new_chunk            (Chunks *chunks, int32_t x, int32_t y);

// GOTO: chunk.c
size_t chunk_index                 (int32_t x, int32_t y);
Chunk *chunk_get_neighbor_by_offset(Chunk *chunk, int8_t xo, int8_t yo);
void   chunk_init                  (Chunk *chunk, Chunks *chunks, int32_t x, int32_t y);
void   chunk_reset                 (Chunk *chunk);
void   chunk_generate_mines        (Chunk *chunk);
void   chunk_numerate_cells        (Chunk *chunk);
#ifdef DEBUG
    void   chunk_log               (Chunk *chunk);
#else  // DEBUG
    #define chunk_log(...)
#endif // DEBUG

// GOTO: cell.c
#define cell_in_chunk_boundaries(x, y) (0 <= (x) && (x) < CHUNK_SIZE && 0 <= (y) && (y) < CHUNK_SIZE)
bool    cell_reveal                (Chunk *chunk, int32_t x, int32_t y);
bool    cell_reveal_neighbors      (Chunk *chunk, int32_t x, int32_t y);
Cell    cell_get_neighbor          (Chunk *chunk, int32_t x, int32_t y, int8_t xo, int8_t yo);
size_t  cell_count_mines           (Chunk *chunk, int32_t x, int32_t y);

// GOTO: save.c
int save(Game *game, const char *filepath);
int load(Game *game, const char *filepath);

typedef enum Cell {
// CellValue 4 bits uint
	CELL_EMPTY       = 0x00,
	CELL_1           = 0x01,
	CELL_2           = 0x02,
	CELL_3           = 0x03,
	CELL_4           = 0x04,
	CELL_5           = 0x05,
	CELL_6           = 0x06,
	CELL_7           = 0x07,
	CELL_8           = 0x08,
	CELL_MINE        = 0x09,

// CellState 4 bit flags
	CELL_QUEUED      = 0x10,
	CELL_REVEALED    = 0x20,
	CELL_FLAGGED     = 0x40,
	CELL_UNREACHABLE = 0x80, // TODO: Make this REACHABLE flag for cells that are reachable from the revealed space. 0 will then become a valid error return to replace what I used UNREACHABLE for.
} Cell;

typedef enum GameState {
	GAME_QUIT,
	GAME_RUNNING,
	GAME_LOST,
	GAME_MAIN_MENU
} GameState;

typedef struct Chunk {
	int32_t  y;
	int32_t  x;
	uint16_t mines_count;
	uint16_t cells_revealed_count;
	bool     win;
	bool     enumerated;
	Chunks  *grid;
	Chunk   *neighbors[9]; // [0] is self
	Cell     cells[CHUNK_SIZE*CHUNK_SIZE];
} Chunk;

// TODO: Create a hash table to store the chunks
typedef struct Chunks {
	size_t  count;
	size_t  capacity;
	Chunk **chunks;
	int64_t seed;
} Chunks;

typedef struct Game {
	GameState state;
	Vector2   mouse_pos;
	int32_t   cellview_size;
	int32_t   chunkview_size;
	Vector2   window;
	Camera2D  camera;
	bool      camera_moved;
	Chunks   *chunks;
} Game;

#endif // ___MINESWEEPER_h___