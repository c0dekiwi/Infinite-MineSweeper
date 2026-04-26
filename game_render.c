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

	snprintf(buf, 500, "Chunk [% 2d,% 2d][% 4d,% 4d] at [%d,%d] | Zoom [%f] | DT [%f]",
		chunk_index_x, chunk_index_y, chunk_world_x, chunk_world_y, cell_x, cell_y, game->camera.zoom, delta_time
	);

	DrawRectangle(0, 0, MeasureText(buf, 42) + 20, 62, (Color){ .a = 180, .r = 255, .g = 55, .b = 41 });
	DrawText(buf, 10, 10, 42, WHITE);
}
#endif // DEBUG

static void game_render_cell(Cell cell, int32_t screen_x, int32_t screen_y, int32_t size) {

	if (!(cell & CELL_REVEALED))
	{
		DrawRectangle(screen_x, screen_y, size, size, (Color){ 12, 12, 12, 255 });
	}
#ifndef DEBUG
	else
#endif // DEBUG
	{
		if ((cell & 0xF) == CELL_MINE) {
			DrawCircle(
				screen_x + size / 2,
				screen_y + size / 2,
				size / 2.5, RED
			);
		}
		else if ((cell & 0xF) != CELL_EMPTY) {
			char cell_num[2] = {0};
			cell_num[0] = (int)(cell & 0xF) + '0';
			int text_size = MeasureText(cell_num, size);
			DrawText(
				cell_num,
				screen_x + size / 2 - text_size / 2,
				screen_y + 2, // That +2's weird but the text looks better centered vertically in the cell with it
				size, WHITE
			);
		}
	}
}

void game_render_chunk(Chunk *chunk, int32_t chunk_size, int32_t cell_size) {
	size_t  y;
	size_t  x;
	int32_t color;
	int32_t cell_screen_x;
	int32_t cell_screen_y;
	Vector2 chunk_pos;

	chunk_pos = (Vector2){ chunk->x * chunk_size, chunk->y * chunk_size };

	// Render the cells
	for (y = 0; y <= CHUNK_SIZE; y++) {
		for (x = 0; x < CHUNK_SIZE && y < CHUNK_SIZE; x++) {
			cell_screen_x = chunk_pos.x + x * cell_size;
			cell_screen_y = chunk_pos.y + y * cell_size;

			game_render_cell(chunk->cells[chunk_index(x, y)], cell_screen_x, cell_screen_y, cell_size);

			// Render the Flag
			if (chunk->cells[chunk_index(x, y)] & CELL_FLAGGED) {
				DrawLineEx(
					(Vector2){ .x = cell_screen_x + 10            , .y = cell_screen_y + 10             },
					(Vector2){ .x = cell_screen_x + cell_size - 10, .y = cell_screen_y + cell_size - 10 },
					4.f, GREEN
				);
				DrawLineEx(
					(Vector2){ .x = cell_screen_x + 10            , .y = cell_screen_y + cell_size - 10 },
					(Vector2){ .x = cell_screen_x + cell_size - 10, .y = cell_screen_y + 10             },
					4.f, GREEN
				);
			}
		}
	}

	// Render the grid
	for (y = 0; y <= CHUNK_SIZE; y++) {
		color = 100 + 80 * (y == 0 || y == CHUNK_SIZE);

		DrawLineEx(
			(Vector2){ .x = chunk_pos.x + y * cell_size, .y = chunk_pos.y              },
			(Vector2){ .x = chunk_pos.x + y * cell_size, .y = chunk_pos.y + chunk_size },
			1.f, (Color){ color, color, color, 255 }
		);
		DrawLineEx(
			(Vector2){ .x = chunk_pos.x             , .y = chunk_pos.y + y * cell_size },
			(Vector2){ .x = chunk_pos.x + chunk_size, .y = chunk_pos.y + y * cell_size },
			1.f, (Color){ color, color, color, 255 }
		);
	}
}

void game_render_running(Game *game) {
	size_t  i;

	BeginMode2D(game->camera);
	for (i = 0; i < game->chunks->count; i++) {
		game_render_chunk(game->chunks->chunks[i], game->chunkview_size, game->cellview_size);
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

void game_render_game_menu(Game *game) {
	Rectangle rect;
	int       text_size;

	game_render_running(game);
	rect = (Rectangle){
		.x = 0, .y = 0,
		.width =  WINDOW_WIDTH ,
		.height = WINDOW_HEIGHT,
	};
	DrawRectangleRec(rect, (Color){ .r = 120, .g = 120, .b = 120, .a = 120 });
	text_size = MeasureText("Infinite Minesweeper", 69);
	DrawText("Infinite Minesweeper", WINDOW_WIDTH / 2 - text_size / 2, WINDOW_HEIGHT / 2 - 69, 69, GREEN);
	text_size = MeasureText("Press [S] to start", 20);
	DrawText("Press [S] to start", WINDOW_WIDTH / 2 - text_size / 2, WINDOW_HEIGHT / 2, 20, WHITE);
}

#endif // ___GAME_RENDER_c___