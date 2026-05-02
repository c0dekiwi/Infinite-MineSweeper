// #define MINESWEEPER_IMPLEMENTATION
#define MINESWEEPER_GLOBALS
#include "minesweeper.h"

// TODO: introduire une limite de reach pour décourvrir les cases

int main(void)
{
	Game game = {0};
	game.window = (Vector2){WINDOW_WIDTH, WINDOW_HEIGHT};

	SetConfigFlags(FLAG_MSAA_4X_HINT);
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(game.window.x, game.window.y, "C0deKiwi's infinite minesweeper");
	SetTargetFPS(120);
	SetExitKey(KEY_NULL);

	game_init(&game);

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
			case GAME_SAVE_MENU: {
				game_save_menu(&game);
			} break;
			case GAME_LOAD_MENU: {
				game_load_menu(&game);
			} break;
			default: break;
		}
		game_render_debug_hud(&game, dt);
		EndDrawing();
	}

	game_close(&game);
	CloseWindow();
	return 0;
}
