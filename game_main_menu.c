#include "minesweeper.h"

static void play_button(Game *game) {
	game->state = GAME_RUNNING;
}

static void load_button(Game *game) {
	FilePathList flush = LoadDroppedFiles();
	UnloadDroppedFiles(flush);
	game->state = GAME_LOAD_MENU;
}

static void save_button(Game *game) {
	game->state = GAME_SAVE_MENU;
}

static void quit_button(Game *game) {
	game->state = GAME_QUIT;
}

void game_main_menu(Game *game) {
	int32_t title_fontsize = game->window.y * 0.1f;
	Vector2 title_position = (Vector2) { game->window.x * .5F, game->window.y * .25f };
	text_render(game->font, "Infinite Minesweeper", title_position, TOP_CENTER, title_fontsize, GREEN);

	size_t nb = 4;
	Button buttons[nb];
	buttons[0] = button("Play", game->window.x * .5f    , game->window.y * .5f                         , game->window.x * .35f          , game->window.y * .08f, CENTER_CENTER, GRAY, GREEN, GREEN, GRAY, play_button);
	buttons[1] = button("Load", game->window.x * .5f - 5, buttons[0].box.y + buttons[0].box.height + 10, game->window.x * .35f * .5f - 5, game->window.y * .08f, CENTER_RIGHT , GRAY, GREEN, GREEN, GRAY, load_button);
	buttons[2] = button("Save", game->window.x * .5f + 5, buttons[0].box.y + buttons[0].box.height + 10, game->window.x * .35f * .5f - 5, game->window.y * .08f, CENTER_LEFT  , GRAY, GREEN, GREEN, GRAY, save_button);
	buttons[3] = button("Quit", game->window.x * .5f    , buttons[2].box.y + buttons[2].box.height + 10, game->window.x * .35f          , game->window.y * .08f, CENTER_CENTER, GRAY, GREEN, GREEN, GRAY, quit_button);

	static Button *clicked_button = NULL;

	for (size_t i = 0; i < nb; i++) {
		if (button_render(game->font, &buttons[i], game->mouse_pos) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			clicked_button = &buttons[i];
	}

	if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
		if (clicked_button && button_hover(clicked_button, game->mouse_pos)) {
			clicked_button->action(game);
		}
		clicked_button = NULL;
	}
}
