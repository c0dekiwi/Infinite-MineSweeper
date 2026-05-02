#ifndef MENU_RENDER_COMMON_C_
#define MENU_RENDER_COMMON_C_

#include "minesweeper.h"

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

Vector2 text_measure(Font font, const char *text, float font_size) {
#ifdef FONT_RENDERING
	return MeasureTextEx(font, text, font_size, 0);
#else
	(void)font;
	return (Vector2) { .x = (float) MeasureText(text, font_size), .y = font_size };
#endif
}

void text_render(Font font, const char *text, Vector2 pos, ElementAnchor anchor, float font_size, Color color) {
	Vector2 ts = text_measure(font, text, font_size);
	Rectangle box = (Rectangle) { .x = pos.x, .y = pos.y, .width = ts.x, .height = ts.y };
	Vector2 offset = anchor_get_offset(anchor, box);

#ifdef FONT_RENDERING
	pos.x -= offset.x;
	pos.y -= offset.y;
	DrawTextEx(font, text, pos, font_size, 0, color);
#else
	(void)font;
	DrawText(text, pos.x - offset.x, pos.y - offset.y, font_size, color);
#endif
}

bool button_hover(Button *button, Vector2 mouse_pos) {
	return inrange(mouse_pos.y, button->box.y - button->offset.y, button->box.y - button->offset.y + button->box.height)
	    && inrange(mouse_pos.x, button->box.x - button->offset.x, button->box.x - button->offset.x + button->box.width);
}

// TODO: Find a better way to control the text alignment within de button
bool button_render(Font font, Button *button, Vector2 mouse_pos) {
	bool hover;

	hover = button_hover(button, mouse_pos);
	DrawRectangle(
		button->box.x - button->offset.x,
		button->box.y - button->offset.y,
		button->box.width,
		button->box.height,
		hover ? button->hover_box_color : button->box_color
	);
	text_render(
		font, button->content,
		(Vector2) {
			.x = button->box.x - button->offset.x + button->box.width / 2,
			.y = button->box.y - button->offset.y + button->box.height / 2
		},
		CENTER_CENTER, button->box.height * 0.75f,
		hover ? button->hover_cnt_color : button->cnt_color
	);
	return hover;
}

#endif // MENU_RENDER_COMMON_C_