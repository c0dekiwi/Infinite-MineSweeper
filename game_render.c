#ifndef ___GAME_RENDER_c___
#define ___GAME_RENDER_c___
#include "minesweeper.h"

#ifdef DEBUG
void game_render_debug_hud(Game *game, float delta_time) {
	int32_t chunk_index_x;
	int32_t chunk_index_y;
	int32_t chunk_world_x;
	int32_t chunk_world_y;
	int32_t cell_x;
	int32_t cell_y;
	char buf[501];

	chunk_index_x = (int32_t)(game->mouse_pos.x + game->camera.target.x * game->camera.zoom) / (int32_t)(game->chunkview_size * game->camera.zoom) - (game->mouse_pos.x + game->camera.target.x * game->camera.zoom < 0);
	chunk_index_y = (int32_t)(game->mouse_pos.y + game->camera.target.y * game->camera.zoom) / (int32_t)(game->chunkview_size * game->camera.zoom) - (game->mouse_pos.y + game->camera.target.y * game->camera.zoom < 0);
	chunk_world_x = (int32_t)(chunk_index_x * game->chunkview_size * game->camera.zoom - game->camera.target.x * game->camera.zoom) - (chunk_index_x * game->chunkview_size * game->camera.zoom - game->camera.target.x * game->camera.zoom < 0.f);
	chunk_world_y = (int32_t)(chunk_index_y * game->chunkview_size * game->camera.zoom - game->camera.target.y * game->camera.zoom) - (chunk_index_y * game->chunkview_size * game->camera.zoom - game->camera.target.y * game->camera.zoom < 0.f);
	cell_x        = (int32_t)(game->mouse_pos.x - chunk_world_x) / (int32_t)(game->cellview_size * game->camera.zoom);
	cell_y        = (int32_t)(game->mouse_pos.y - chunk_world_y) / (int32_t)(game->cellview_size * game->camera.zoom);

	chunk_index_x = chunk_index_x + (cell_x < 0) * -1 + (cell_x >= CHUNK_SIZE);
	chunk_index_y = chunk_index_y + (cell_y < 0) * -1 + (cell_y >= CHUNK_SIZE);
	cell_x        = (cell_x + CHUNK_SIZE) % CHUNK_SIZE;
	cell_y        = (cell_y + CHUNK_SIZE) % CHUNK_SIZE;

	sprintf_s(buf, 500, "Chunk [% 2d,% 2d][% 4d,% 4d] at [%d,%d] | Zoom [%f] | DT [%f]",
		chunk_index_x, chunk_index_y, chunk_world_x, chunk_world_y, cell_x, cell_y, game->camera.zoom, delta_time
	);

	DrawRectangle(0, 0, MeasureText(buf, 42) + 20, 62, (Color){ .a = 180, .r = 255, .g = 55, .b = 41 });
	DrawText(buf, 10, 10, 42, WHITE);
}
#endif // DEBUG

static void game_render_cell_content(Cell cell, int32_t x, int32_t y, int32_t size) {
	if ((cell & 0xF) == CELL_MINE) {
		DrawCircle(
			x + size / 2,
			y + size / 2,
			size / 2.5, RED
		);
	}
	else if ((cell & 0xF) != CELL_EMPTY) {
		char cell_num[2] = {0};
		cell_num[0] = (int)(cell & 0xF) + '0';
		int text_size = MeasureText(cell_num, size);
		DrawText(
			cell_num,
			x + size / 2 - text_size / 2,
			y + 2, // That +2's weird but the text looks better centered vertically in the cell with it
			size, WHITE
		);
	}
}

static void game_render_grid(Vector2 chunk_pos, int32_t chunk_size, int32_t cell_size) {
	size_t i;

	for (i = 0; i <= CHUNK_SIZE; i++) {
		DrawLineEx(
			(Vector2){ .x = chunk_pos.x + i * cell_size, .y = chunk_pos.y              },
			(Vector2){ .x = chunk_pos.x + i * cell_size, .y = chunk_pos.y + chunk_size },
			1.f, (Color){ 100, 100, 100, 255 }
		);
		DrawLineEx(
			(Vector2){ .x = chunk_pos.x             , .y = chunk_pos.y + i * cell_size },
			(Vector2){ .x = chunk_pos.x + chunk_size, .y = chunk_pos.y + i * cell_size },
			1.f, (Color){ 100, 100, 100, 255 }
		);
	}
}

void game_render_running(Game *game) {
	Chunk  *current_chunk;
	size_t  i;
	size_t  x;
	size_t  y;
	int32_t cell_x_coord;
	int32_t cell_y_coord;
	Vector2 chunk_pos;

	BeginMode2D(game->camera);
	for (i = 0; i < game->chunks->count; i++) {
		current_chunk = game->chunks->chunks[i];
		chunk_pos = (Vector2){ current_chunk->x * game->chunkview_size, current_chunk->y * game->chunkview_size };

		// draw the cells
		for (y = 0; y < CHUNK_SIZE; y++) {
			for (x = 0; x < CHUNK_SIZE; x++) {
				cell_x_coord = chunk_pos.x + x * game->cellview_size;
				cell_y_coord = chunk_pos.y + y * game->cellview_size;

#ifdef DEBUG
				if (!(current_chunk->cells[chunk_index(x, y)] & CELL_REVEALED)) {
					DrawRectangle(cell_x_coord, cell_y_coord, game->cellview_size, game->cellview_size, (Color){ 12, 12, 12, 255 });
				}
				game_render_cell_content(current_chunk->cells[chunk_index(x, y)], cell_x_coord, cell_y_coord, game->cellview_size);
#else  // DEBUG
				if (!(current_chunk->cells[chunk_index(x, y)] & CELL_REVEALED)) {
					DrawRectangle(cell_x_coord, cell_y_coord, game->cellview_size, game->cellview_size, (Color){ 12, 12, 12, 255 });
				} else {
					game_render_cell_content(current_chunk->cells[chunk_index(x, y)], cell_x_coord, cell_y_coord, game->cellview_size);
				}
#endif // DEBUG
				if (current_chunk->cells[chunk_index(x, y)] & CELL_FLAGGED) {
					DrawLineEx(
						(Vector2){ .x = cell_x_coord + 10                      , .y = cell_y_coord + 10                       },
						(Vector2){ .x = cell_x_coord + game->cellview_size - 10, .y = cell_y_coord + game->cellview_size - 10 },
						4.f, GREEN
					);
					DrawLineEx(
						(Vector2){ .x = cell_x_coord + 10                      , .y = cell_y_coord + game->cellview_size - 10 },
						(Vector2){ .x = cell_x_coord + game->cellview_size - 10, .y = cell_y_coord + 10                       },
						4.f, GREEN
					);
				}
			}
		}

		// draw the grid
		game_render_grid(chunk_pos, game->chunkview_size, game->cellview_size);
	}
	EndMode2D();
}

void game_render_game_lost(Game *game) {
	Rectangle rect;
	int       text_size;

	game_render_running(game);
	rect = (Rectangle){
		.x = 0, .y = 0,
		.width =  WINDOW_WIDTH ,
		.height = WINDOW_HEIGHT,
	};
	DrawRectangleRec(rect, (Color){ .r = 120, .g = 120, .b = 120, .a = 120 });
	text_size = MeasureText("Game Over", 69);
	DrawText("Game Over", WINDOW_WIDTH / 2 - text_size / 2, WINDOW_HEIGHT / 2 - 69, 69, RED);
	text_size = MeasureText("Press [R] to retry", 20);
	DrawText("Press [R] to retry", WINDOW_WIDTH / 2 - text_size / 2, WINDOW_HEIGHT / 2, 20, WHITE);
}

#endif // ___GAME_RENDER_c___