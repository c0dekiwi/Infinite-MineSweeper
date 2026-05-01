#include <stdarg.h>
#include <string.h>
#include "minesweeper.h"

#define ANCHOR_TOP_LEFT(rect)      ((Vector2) { .x = 0               , .y = 0                 })
#define ANCHOR_TOP_CENTER(rect)    ((Vector2) { .x = (rect).width / 2, .y = 0                 })
#define ANCHOR_TOP_RIGHT(rect)     ((Vector2) { .x = (rect).width    , .y = 0                 })

#define ANCHOR_CENTER_LEFT(rect)   ((Vector2) { .x = 0               , .y = (rect).height / 2 })
#define ANCHOR_CENTER_CENTER(rect) ((Vector2) { .x = (rect).width / 2, .y = (rect).height / 2 })
#define ANCHOR_CENTER_RIGHT(rect)  ((Vector2) { .x = (rect).width    , .y = (rect).height / 2 })

#define ANCHOR_BOTTOM_LEFT(rect)   ((Vector2) { .x = 0               , .y = (rect).height     })
#define ANCHOR_BOTTOM_CENTER(rect) ((Vector2) { .x = (rect).width / 2, .y = (rect).height     })
#define ANCHOR_BOTTOM_RIGHT(rect)  ((Vector2) { .x = (rect).width    , .y = (rect).height     })

#define inrange(n, range_start, range_end) (range_start) <= (n) && (n) <= (range_end)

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

typedef void (*button_action_t)(Game*);

Vector2 anchor_get_offset(ElementAnchor anchor, Rectangle box) {
	switch (anchor) {
		case TOP_LEFT:      return ANCHOR_TOP_LEFT(box);
		case TOP_CENTER:    return ANCHOR_TOP_CENTER(box);
		case TOP_RIGHT:     return ANCHOR_TOP_RIGHT(box);
		case CENTER_LEFT:   return ANCHOR_CENTER_LEFT(box);
		case CENTER_CENTER: return ANCHOR_CENTER_CENTER(box);
		case CENTER_RIGHT:  return ANCHOR_CENTER_RIGHT(box);
		case BOTTOM_LEFT:   return ANCHOR_BOTTOM_LEFT(box);
		case BOTTOM_CENTER: return ANCHOR_BOTTOM_CENTER(box);
		case BOTTOM_RIGHT:  return ANCHOR_BOTTOM_RIGHT(box);
	}
	return ANCHOR_CENTER_CENTER(box);
}

Button button(const char *content, const float x, const float y, const float w, const float h, ElementAnchor anchor, const Color box_color, const Color content_color, const Color hover_box_color, const Color hover_content_color, button_action_t button_action) {
	return (Button) {
		.box = (Rectangle) { .x = x, .y = y, .width = w, .height = h },
		.offset = anchor_get_offset(anchor, (Rectangle) { .x = x, .y = y, .width = w, .height = h }),
		.box_color = box_color,
		.cnt_color = content_color,
		.content = content,
		.hover_box_color = hover_box_color,
		.hover_cnt_color = hover_content_color,
		.action = button_action
	};
}

static void render_text(const char *text, Vector2 pos, ElementAnchor anchor, float font_size, Color color) {
	Rectangle box = (Rectangle) { .x = pos.x, .y = pos.y, .width = MeasureText(text, font_size), .height = font_size };
	Vector2 offset = anchor_get_offset(anchor, box);

	DrawText(text, pos.x - offset.x, pos.y - offset.y, font_size, color);
}

static bool button_hover(Button *button, Vector2 mouse_pos) {
	return inrange(mouse_pos.y, button->box.y - button->offset.y, button->box.y - button->offset.y + button->box.height)
	    && inrange(mouse_pos.x, button->box.x - button->offset.x, button->box.x - button->offset.x + button->box.width);
}

// TODO: Find a better way to control the text alignment within de button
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
	render_text(
		button->content,
		(Vector2) {
			.x = button->box.x - button->offset.x + button->box.width / 2,
			.y = button->box.y - button->offset.y + button->box.height / 2
		},
		CENTER_CENTER, button->box.height * 0.75f,
		hover ? button->hover_cnt_color : button->cnt_color
	);
	return hover;
}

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
	int32_t title_fontsize = game->window.y * 0.1f;
	Vector2 title_position = (Vector2) { game->window.x * .5F, game->window.y * .25f };
	render_text("Infinite Minesweeper", title_position, TOP_CENTER, title_fontsize, GREEN);

	size_t nb = 2;
	Button menu_buttons[nb];
	vertically_aligned_buttons(menu_buttons, game->window.x / 2, game->window.y / 2,
		game->window.x * .35f, game->window.y * .08f, 10.f,
		CENTER_CENTER, GRAY, GREEN,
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
