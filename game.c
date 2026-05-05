#ifndef ___GAME_c___
#define ___GAME_c___
#include "minesweeper.h"

void game_init(Game *game) {
	game->state = GAME_MAIN_MENU;

	game->cellview_size  = 50;
	game->chunkview_size = game->cellview_size * CHUNK_SIZE;

	game->window = (Vector2) { .x = WINDOW_WIDTH, .y = WINDOW_HEIGHT };
	game->camera = (Camera2D){
		.target = {
			.x = -(game->window.x / 2 - game->chunkview_size / 2),
			.y = -(game->window.y / 2 - game->chunkview_size / 2),
		},
		.zoom = 1.f, .rotation = 0.f, .offset = { .x = 0, .y = 0 }
	};

	game->chunks = calloc(1, sizeof(*game->chunks));
	assert(game->chunks != NULL && "game_init: Allocation failed");
	game->chunks->seed = 9876543210;
	chunks_new_chunk(game->chunks, 0, 0);

	game->font = LoadFontEx("./assets/fonts/JuliaMono-Bold.ttf", 150, NULL, 0);
}

void game_close(Game *game) {
	size_t i;

	for (i = 0; i < game->chunks->count; i++) {
		free(game->chunks->chunks[i]);
		game->chunks->chunks[i] = NULL;
	}
	free(game->chunks->chunks);
	free(game->chunks);
	game->chunks = NULL;
	UnloadFont(game->font);
}

void game_reset(Game *game, GameState state) {
	game_close(game);
	game_init(game);
	game->state = state;
}

void game_update(Game *game, float delta_time) {
	(void)delta_time;

	game->mouse_pos = GetMousePosition();

	game->window = (Vector2) { GetScreenWidth(), GetScreenHeight() };

	game->camera.target.x += (game->window.x / 2 / game->camera.zoom);
	game->camera.target.y += (game->window.y / 2 / game->camera.zoom);
	game->camera.zoom += (float)GetMouseWheelMove()*0.1f;
	if      (game->camera.zoom > 3.0f) game->camera.zoom = 3.0f;
	else if (game->camera.zoom < 0.1f) game->camera.zoom = 0.1f;
	game->camera.target.x -= (game->window.x / 2 / game->camera.zoom);
	game->camera.target.y -= (game->window.y / 2 / game->camera.zoom);
}

void game_control_gameplay(Game *game, float delta_time) {
	(void)delta_time;

	int32_t chunk_index_y;
	int32_t chunk_index_x;
	int32_t chunk_world_x;
	int32_t chunk_world_y;
	int32_t cell_x;
	int32_t cell_y;
	Chunk  *current_chunk;
	Vector2 mouse_delta;

	chunk_index_x = (int32_t)(game->mouse_pos.x + game->camera.target.x * game->camera.zoom) / (int32_t)(game->chunkview_size * game->camera.zoom) - (game->mouse_pos.x + game->camera.target.x * game->camera.zoom < 0);
	chunk_index_y = (int32_t)(game->mouse_pos.y + game->camera.target.y * game->camera.zoom) / (int32_t)(game->chunkview_size * game->camera.zoom) - (game->mouse_pos.y + game->camera.target.y * game->camera.zoom < 0);
	chunk_world_x = (int32_t)(chunk_index_x * game->chunkview_size * game->camera.zoom - game->camera.target.x * game->camera.zoom) - (chunk_index_x * game->chunkview_size * game->camera.zoom - game->camera.target.x * game->camera.zoom < 0.f);
	chunk_world_y = (int32_t)(chunk_index_y * game->chunkview_size * game->camera.zoom - game->camera.target.y * game->camera.zoom) - (chunk_index_y * game->chunkview_size * game->camera.zoom - game->camera.target.y * game->camera.zoom < 0.f);
	cell_x        = (int32_t)(game->mouse_pos.x - chunk_world_x) / (int32_t)(game->cellview_size * game->camera.zoom);
	cell_y        = (int32_t)(game->mouse_pos.y - chunk_world_y) / (int32_t)(game->cellview_size * game->camera.zoom);

	// In testing, with the zoom, cell_x or cell_y would sometimes be out of bounds by 1. Probably because of floating point error ?
	// I'm handling the case here by offsetting the chunk coordinates as needed and clamping the x & y of the cell in the correct range
	// I don't know that this takes care of the issue, but I haven't seen an out of bounds access since. (I have asserts all over the code for that)
	chunk_index_x = chunk_index_x + (cell_x < 0) * -1 + (cell_x >= CHUNK_SIZE);
	chunk_index_y = chunk_index_y + (cell_y < 0) * -1 + (cell_y >= CHUNK_SIZE);
	cell_x        = (cell_x + CHUNK_SIZE) % CHUNK_SIZE;
	cell_y        = (cell_y + CHUNK_SIZE) % CHUNK_SIZE;
	current_chunk = chunks_get_chunk(game->chunks, chunk_index_x, chunk_index_y);
	//

	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		game->camera_moved = false;
	}

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
		mouse_delta = GetMouseDelta();
		if ((int)mouse_delta.x || (int)mouse_delta.y) game->camera_moved = true;
		game->camera.target.y -= mouse_delta.y / game->camera.zoom;
		game->camera.target.x -= mouse_delta.x / game->camera.zoom;
	}

	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		if (current_chunk && !game->camera_moved) {
			if (!(current_chunk->cells[chunk_index(cell_x, cell_y)] & CELL_FLAGGED)) {
				if ((current_chunk->cells[chunk_index(cell_x, cell_y)] & CELL_REVEALED && cell_reveal_neighbors(current_chunk, cell_x, cell_y)) ||
				    (!(current_chunk->cells[chunk_index(cell_x, cell_y)] & CELL_REVEALED) && cell_reveal(current_chunk, cell_x, cell_y)))
					game->state = GAME_LOST;
				if (current_chunk->cells_revealed_count == CHUNK_SIZE*CHUNK_SIZE - current_chunk->mines_count)
					current_chunk->state = CHUNK_COMPLETE;
			}
		}
	}

	if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
		if (current_chunk && !(current_chunk->cells[chunk_index(cell_x, cell_y)] & CELL_REVEALED))
			current_chunk->cells[chunk_index(cell_x, cell_y)] ^= CELL_FLAGGED;
	}

	if (IsKeyPressed(KEY_ESCAPE)) game->state = GAME_MAIN_MENU;

#ifdef DEBUG
	if (IsKeyPressed(KEY_L))
		chunk_log(current_chunk);
	if (IsKeyPressed(KEY_R))
		game_reset(game, GAME_RUNNING);
	if (IsKeyPressed(KEY_B))
		chunk_reset(current_chunk);
	if (IsKeyPressed(KEY_N)) {
		chunk_numerate_cells(current_chunk);
	}
#endif // DEBUG
}

void game_control_game_lost(Game *game, float delta_time) {
	(void)delta_time;

	if (IsKeyPressed(KEY_R)) game_reset(game, GAME_RUNNING);
	if (IsKeyPressed(KEY_ESCAPE)) game_reset(game, GAME_MAIN_MENU);
}

#endif // ___GAME_c___