// #define MINESWEEPER_IMPLEMENTATION
#include "minesweeper.h"

// #include "chunks.c"
// #include "chunk.c"
// #include "cell.c"
// #include "game.c"

int main(void)
{
	Game game = {0};
	game_init(&game);

	SetConfigFlags(FLAG_MSAA_4X_HINT);
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "C0deKiwi's infinite minesweeper");
	SetTargetFPS(120);

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground((Color){ 42, 42, 42, 255 });
		float dt = GetFrameTime();

		game_update(&game, dt);
		switch (game.state) {
			case GAME_RUNNING: {
				game_control_gameplay(&game, dt);
				game_render_running  (&game);
			} break;
			case GAME_LOST: {
				game_control_game_lost(&game, dt);
				game_render_game_lost (&game);
			} break;
			case GAME_MENU: {
				game_control_game_menu(&game, dt);
				game_render_game_menu (&game);
			} break;
		}
		game_control_global(&game, dt);
		game_render_debug_hud(&game, dt);

		EndDrawing();
	}

	game_close(&game);
	CloseWindow();
	return 0;
}
