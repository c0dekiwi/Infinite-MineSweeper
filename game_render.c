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

	Vector2 tsize = text_measure(game->font, buf, game->window.y * .02f);
	DrawRectangle(0, 0, tsize.x + 20, tsize.y + 20, (Color){ .a = 180, .r = 255, .g = 55, .b = 41 });
	text_render(game->font, buf, (Vector2){ 10, 10 }, TOP_LEFT, game->window.y * .02f, WHITE);
}
#endif // DEBUG

static void game_render_cell(Cell cell, int32_t screen_x, int32_t screen_y, int32_t size) {
	char cell_num[2];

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
			cell_num[0] = (int)(cell & 0xF) + '0';
			cell_num[1] = '\0';
#ifndef DEBUG
			text_render(
				GetFontDefault(), cell_num,
				(Vector2) {
					.x = screen_x + size / 2,
					.y = screen_y + size / 2 + 2 // That +2's weird but the text looks better centered vertically in the cell with it
				}, CENTER_CENTER, size, WHITE
			);
#else // DEBUG
			Color ncolor = WHITE;
			if (!(cell & CELL_REVEALED)) ncolor = GRAY;
			text_render(
				GetFontDefault(), cell_num,
				(Vector2) {
					.x = screen_x + size / 2,
					.y = screen_y + size / 2 + 2 // That +2's weird but the text looks better centered vertically in the cell with it
				}, CENTER_CENTER, size, ncolor
			);
#endif // DEBUG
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

	if (chunk->state != CHUNK_ALIVE) {
		Color fill = (Color){ .a = 150, .r = 255, .g = 0, .b = 0 };
		if (chunk->state == CHUNK_COMPLETE)
			fill = (Color){ .a = 150, .r = 0, .g = 255, .b = 0 };
		DrawRectangle(chunk_pos.x, chunk_pos.y, chunk_size, chunk_size, fill);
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

	game_render_running(game);
	rect = (Rectangle){
		.x = 0, .y = 0,
		.width =  game->window.x,
		.height = game->window.y,
	};
	DrawRectangleRec(rect, (Color){ .r = 120, .g = 120, .b = 120, .a = 120 });
	text_render(game->font, "Game Over"         , (Vector2) { game->window.x / 2, game->window.y / 2 }, BOTTOM_CENTER, 69, RED  );
	text_render(game->font, "Press [R] to retry", (Vector2) { game->window.x / 2, game->window.y / 2 }, TOP_CENTER   , 20, WHITE);
}

#endif // ___GAME_RENDER_c___