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
	const char *content;
	Color box_color;
	Color cnt_color;
	Color hover_box_color;
	Color hover_cnt_color;
	void (*action)(Game*);
} Button;

#define inrange(n, range_start, range_end) (range_start) <= (n) && (n) <= (range_end)

static bool button_hover(Button *button, Vector2 mouse_pos) {
	return inrange(mouse_pos.y, button->box.y - button->offset.y, button->box.y - button->offset.y + button->box.height)
	    && inrange(mouse_pos.x, button->box.x - button->offset.x, button->box.x - button->offset.x + button->box.width);
}

static bool button_render(Button *button, Vector2 mouse_pos) {
	bool hover;

	hover = button_hover(button, mouse_pos);
	DrawRectangle(
		button->box.x - button->offset.x,
		button->box.y - button->offset.y,
		button->box.width,
		button->box.height,
		hover ? button->hover_box_color : button->box_color
	);
	render_text_centered(
		button->content,
		button->box.x - button->offset.x + button->box.width / 2,
		button->box.y - button->offset.y + button->box.height / 2,
		button->box.height * 0.75f,
		hover ? button->hover_cnt_color : button->cnt_color
	);
	return hover;
}

#define ANCHOR_TOP(rect)           (0)
#define ANCHOR_BOTTOM(rect)        ((rect).height)
#define ANCHOR_CENTER_W(rect)      ((rect).width / 2)
#define ANCHOR_CENTER_H(rect)      ((rect).height / 2)
#define ANCHOR_LEFT(rect)          (0)
#define ANCHOR_RIGHT(rect)         ((rect).width)

#define ANCHOR_TOP_LEFT(rect)      ((Vector2) { .x = ANCHOR_LEFT(rect)    , .y = ANCHOR_TOP(rect)      })
#define ANCHOR_TOP_CENTER(rect)    ((Vector2) { .x = ANCHOR_CENTER_W(rect), .y = ANCHOR_TOP(rect)      })
#define ANCHOR_TOP_RIGHT(rect)     ((Vector2) { .x = ANCHOR_RIGHT(rect)   , .y = ANCHOR_TOP(rect)      })

#define ANCHOR_CENTER_LEFT(rect)   ((Vector2) { .x = ANCHOR_LEFT(rect)    , .y = ANCHOR_CENTER_H(rect) })
#define ANCHOR_CENTER_CENTER(rect) ((Vector2) { .x = ANCHOR_CENTER_W(rect), .y = ANCHOR_CENTER_H(rect) })
#define ANCHOR_CENTER_RIGHT(rect)  ((Vector2) { .x = ANCHOR_RIGHT(rect)   , .y = ANCHOR_CENTER_H(rect) })

#define ANCHOR_BOTTOM_LEFT(rect)   ((Vector2) { .x = ANCHOR_LEFT(rect)    , .y = ANCHOR_BOTTOM(rect)   })
#define ANCHOR_BOTTOM_CENTER(rect) ((Vector2) { .x = ANCHOR_CENTER_W(rect), .y = ANCHOR_BOTTOM(rect)   })
#define ANCHOR_BOTTOM_RIGHT(rect)  ((Vector2) { .x = ANCHOR_RIGHT(rect)   , .y = ANCHOR_BOTTOM(rect)   })

typedef enum ElementAnchor {
	TOP_LEFT     ,
	TOP_CENTER   ,
	TOP_RIGHT    ,
	CENTER_LEFT  ,
	CENTER_CENTER,
	CENTER_RIGHT ,
	BOTTOM_LEFT  ,
	BOTTOM_CENTER,
	BOTTOM_RIGHT ,
} ElementAnchor;

typedef void (*button_action_t)(Game*);
Button button(const char *content, const float x, const float y, const float w, const float h, ElementAnchor anchor, const Color box_color, const Color content_color, const Color hover_box_color, const Color hover_content_color, button_action_t button_action) {
	Button button = (Button) {
		.box = (Rectangle) { .x = x, .y = y, .width = w, .height = h },
		.box_color = box_color,
		.cnt_color = content_color,
		.content = content,
		.hover_box_color = hover_box_color,
		.hover_cnt_color = hover_content_color,
		.action = button_action
	};
	switch (anchor) {
		case TOP_LEFT:      { button.offset = ANCHOR_TOP_LEFT(button.box);       } break;
		case TOP_CENTER:    { button.offset = ANCHOR_TOP_CENTER(button.box);     } break;
		case TOP_RIGHT:     { button.offset = ANCHOR_TOP_RIGHT(button.box);      } break;
		case CENTER_LEFT:   { button.offset = ANCHOR_CENTER_LEFT(button.box);    } break;
		case CENTER_CENTER: { button.offset = ANCHOR_CENTER_CENTER(button.box);  } break;
		case CENTER_RIGHT:  { button.offset = ANCHOR_CENTER_RIGHT(button.box);   } break;
		case BOTTOM_LEFT:   { button.offset = ANCHOR_BOTTOM_LEFT(button.box);    } break;
		case BOTTOM_CENTER: { button.offset = ANCHOR_BOTTOM_CENTER(button.box);  } break;
		case BOTTOM_RIGHT:  { button.offset = ANCHOR_BOTTOM_RIGHT(button.box);   } break;
	}
	return button;
}

#include <stdarg.h>
#include <string.h>

static void vertically_aligned_buttons(Button *buttons, float x, float y, float sx, float sy, float spacing, ElementAnchor a, Color boxc, Color cntc, size_t n, ...) {
	va_list va;

	va_start(va, n);

	for (size_t i = 0; i < n; i++) {
		const char *content = (char*)va_arg(va, char*);
		button_action_t button_action = (button_action_t)va_arg(va, button_action_t);
		buttons[i] = button(
			content,
			x, y + ((sy + spacing) * i),
			sx, sy, a, boxc, cntc, cntc, boxc,
			button_action
		);
	}

	va_end(va);
}

void play_button_action(Game *game) {
	game->state = GAME_RUNNING;
}

void quit_button_action(Game *game) {
	game->state = GAME_QUIT;
}

void game_main_menu(Game *game) {
	render_text_centered("Infinite Minesweeper", game->window.x / 2, game->window.y / 2 - 69 / 2, 69, GREEN);

	size_t nb = 2;
	Button menu_buttons[nb];
	vertically_aligned_buttons(menu_buttons, game->window.x / 2, game->window.y / 2,
		game->window.x * .2f, game->window.y * .05f, 10.f,
		TOP_CENTER, GRAY, GREEN,
		nb, "Play", play_button_action, "Quit", quit_button_action
	);

	static Button *clicked_button = NULL;

	for (size_t i = 0; i < nb; i++) {
		if (button_render(&menu_buttons[i], game->mouse_pos) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
			clicked_button = &menu_buttons[i];
	}

	if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
		if (clicked_button && button_hover(clicked_button, game->mouse_pos)) {
			clicked_button->action(game);
		}
		clicked_button = NULL;
	}
}
