#include "minesweeper.h"

static void render_text_centered(const char *text, int32_t screen_x, int32_t screen_y, float font_size, Color color) {
	DrawText(
		text,
		screen_x - MeasureText(text, font_size) / 2,
		screen_y - font_size / 2,
		font_size,
		color
	);
}

typedef struct Button {
	Rectangle box;
	Vector2 offset;
	char *content;
	Color box_color;
	Color cnt_color;
	Color hover_box_color;
	Color hover_cnt_color;
} Button;

static bool button_hover(Button *button, Vector2 mouse_pos, Vector2 offset) {
	return button->box.x - offset.x <= mouse_pos.x
	    && mouse_pos.x <= button->box.x - offset.x + button->box.width
	    && button->box.y - offset.y <= mouse_pos.y
	    && mouse_pos.y <= button->box.y - offset.y + button->box.height;
}

static bool button_render(Button *button, Vector2 mouse_pos, Vector2 offset) {
	bool hover;
	
	hover = button_hover(button, mouse_pos, offset);
	DrawRectangle(
		button->box.x - offset.x,
		button->box.y - offset.y,
		button->box.width,
		button->box.height,
		hover ? button->hover_box_color : button->box_color
	);
	render_text_centered(
		button->content,
		button->box.x - offset.x + button->box.width / 2,
		button->box.y - offset.y + button->box.height / 2,
		button->box.height * 0.75f,
		hover ? button->hover_cnt_color : button->cnt_color
	);
	return hover;
}

#define BUTTON(button_BOX, button_OFFSET, button_CONTENT, button_BOX_COLOR, button_CNT_COLOR) \
	(Button) { \
		.box = (button_BOX), \
		.offset = (button_OFFSET), \
		.content = (button_CONTENT), \
		.box_color = (button_BOX_COLOR), \
		.cnt_color = (button_CNT_COLOR) \
	}

#define BUTTON_RENDER_TOP_LEFT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = 0, .y = 0 })))
#define BUTTON_HOVER_TOP_LEFT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = 0, .y = 0 })))
#define BUTTON_RENDER_TOP_CENTER(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = 0 })))
#define BUTTON_HOVER_TOP_CENTER(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = 0 })))
#define BUTTON_RENDER_TOP_RIGHT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = 0 })))
#define BUTTON_HOVER_TOP_RIGHT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = 0 })))

#define BUTTON_RENDER_CENTER_LEFT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = 0, .y = (button)->box.height / 2 })))
#define BUTTON_HOVER_CENTER_LEFT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = 0, .y = (button)->box.height / 2 })))
#define BUTTON_RENDER_CENTER_CENTER(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = (button)->box.height / 2 })))
#define BUTTON_HOVER_CENTER_CENTER(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = (button)->box.height / 2 })))
#define BUTTON_RENDER_CENTER_RIGHT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = (button)->box.height / 2 })))
#define BUTTON_HOVER_CENTER_RIGHT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = (button)->box.height / 2 })))

#define BUTTON_RENDER_BOTTOM_LEFT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = 0, .y = (button)->box.height })))
#define BUTTON_HOVER_BOTTOM_LEFT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = 0, .y = (button)->box.height })))
#define BUTTON_RENDER_BOTTOM_CENTER(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = (button)->box.height })))
#define BUTTON_HOVER_BOTTOM_CENTER(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width / 2, .y = (button)->box.height })))
#define BUTTON_RENDER_BOTTOM_RIGHT(button, mouse_pos) (button_render((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = (button)->box.height })))
#define BUTTON_HOVER_BOTTOM_RIGHT(button, mouse_pos) (button_hover((button), (mouse_pos), ((Vector2) { .x = (button)->box.width, .y = (button)->box.height })))

void game_main_menu(Game *game) {
	render_text_centered("Infinite Minesweeper", game->window.x / 2, game->window.y / 2 - 69 / 2, 69, GREEN);
	// render_text_centered("Press [S] to start", game->window.x / 2, game->window.y / 2 + 20 / 2, 20, WHITE);

	Button play = (Button){
		(Rectangle) {
			.x = game->window.x / 2,
			.y = game->window.y / 2,
			.width = 200,
			.height = 70,
		},
		.content = "Play",
		.box_color = GRAY,
		.cnt_color = GREEN,
		.hover_box_color = GREEN,
		.hover_cnt_color = GRAY,
	};
	Button quit = (Button){
		(Rectangle) {
			.x = game->window.x / 2,
			.y = game->window.y / 2 + 80,
			.width = 200,
			.height = 70,
		},
		.content = "Quit",
		.box_color = GRAY,
		.cnt_color = GREEN,
		.hover_box_color = GREEN,
		.hover_cnt_color = GRAY,
	};

	static Button *clicked_button = NULL;

	if (BUTTON_RENDER_TOP_CENTER(&play, game->mouse_pos) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		clicked_button = &play;
	if (BUTTON_RENDER_TOP_CENTER(&quit, game->mouse_pos) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
		clicked_button = &quit;

	if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
		if (BUTTON_HOVER_TOP_CENTER(clicked_button, game->mouse_pos)) {
			if (clicked_button == &play)
				game->state = GAME_RUNNING;
			else if (clicked_button == &quit)
				game->state = GAME_QUIT;
		}
		clicked_button = NULL;
	}
}
