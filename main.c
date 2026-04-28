// #define MINESWEEPER_IMPLEMENTATION
#include "minesweeper.h"

int main(void)
{
	Game game = {0};
	game_init(&game);

	SetConfigFlags(FLAG_MSAA_4X_HINT);
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(game.window.x, game.window.y, "C0deKiwi's infinite minesweeper");
	SetTargetFPS(120);

	while (!WindowShouldClose() && game.state != GAME_QUIT) {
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
			case GAME_MAIN_MENU: {
				game_main_menu(&game);
			} break;
			default: break;
		}
		game_control_global(&game, dt);
		game_render_debug_hud(&game, dt);

		EndDrawing();
	}

	game_close(&game);
	CloseWindow();
	return 0;
}
