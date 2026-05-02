#include <stdio.h>
#include <string.h>
#include <sys/time.h>
#include "minesweeper.h"

#define writeibe(T, v, file)                 \
do {                                         \
    assert(file && "WTF are u writing?");    \
    for (size_t i = 0; i < sizeof(T); i++) { \
        uint8_t b = (v >> (i * 8)) & 0xFF;   \
        fwrite(&b, sizeof(b), 1, file);      \
    }                                        \
} while (0)

#define readibe(T, v, file)                  \
do {                                         \
    assert(file && "WTF are u reading?");    \
    v = 0;                                   \
    for (size_t i = 0; i < sizeof(T); i++) { \
        uint8_t b;                           \
        fread(&b, sizeof(b), 1, file);       \
        v |= (T)b << (i * 8);                \
    }                                        \
} while (0)

size_t SaveBufferSize = 0;
char SaveBuffer[256 + 7] = {0};

static int save(Game *game, const char *filepath) {
	if (!game || !filepath) return 1;

	FILE *file = fopen(filepath, "wb");
	if (!file) return 2;

	printf("Seed: %lld\n", game->chunks->seed);
	printf("Count: %zu\n", game->chunks->count);

	writeibe(uint64_t, game->chunks->seed, file);
	writeibe(size_t, game->chunks->count, file);

	for (size_t i = 0; i < game->chunks->count; i++) {
		Chunk *chunk = game->chunks->chunks[i];
		writeibe(int32_t, chunk->x, file);
		writeibe(int32_t, chunk->y, file);
		for (size_t j = 0; j < CHUNK_SIZE*CHUNK_SIZE; j++) {
			writeibe(uint8_t, (uint8_t)chunk->cells[j], file);
		}
	}

	fclose(file);

	return 0;
}

static int load(Game *game, const char *filepath) {
	if (!game || !filepath) return 1;

	FILE *file = fopen(filepath, "rb");
	if (!file) return 2;

	if (fseek(file, 0, SEEK_END) < 0) return 2;
	long data_size = ftell(file);
	if (data_size < 0) return 2;
	if (fseek(file, 0, SEEK_SET) < 0) return 2;

	printf("Data Size: %ld\n", data_size);

	game_close(game);
	game_init(game);

	free(game->chunks->chunks);
	game->chunks->capacity = 0;
	game->chunks->count = 0;
	game->chunks->seed = 0;

	readibe(uint64_t, game->chunks->seed, file);
	size_t count;
	readibe(size_t, count, file);

	game->chunks->capacity = game->chunks->count * 2;
	game->chunks->chunks = calloc(game->chunks->capacity + 1, sizeof(*game->chunks->chunks));
	assert(game->chunks->chunks != NULL && ERROR_MESSAGE("Buy more RAM lol"));

	printf("Seed: %lld\n", game->chunks->seed);
	printf("Count: %zu\n", game->chunks->count);

	for (size_t i = 0; i < count; i++) {
		int64_t x, y;
		readibe(uint32_t, x, file);
		readibe(uint32_t, y, file);
		Chunk *chunk = chunks_new_chunk(game->chunks, x, y);
		for (size_t j = 0; j < CHUNK_SIZE*CHUNK_SIZE; j++) {
			uint8_t c;
			readibe(uint8_t, c, file);
			chunk->cells[j] = c;
		}
	}

	fclose(file);

	memset(SaveBuffer, 0, SaveBufferSize);
	const char *filepath_noext = GetFileNameWithoutExt(filepath);
	SaveBufferSize = strlen(filepath_noext);
	memcpy(SaveBuffer, filepath_noext, SaveBufferSize);
	game->state = GAME_RUNNING;

	return 0;
}

static void save_button(Game *game) {
	if (SaveBufferSize) {
		memcpy(&SaveBuffer[SaveBufferSize], ".ckims", sizeof(char) * 7);
		printf("%s\n", SaveBuffer);
		save(game, SaveBuffer);
		memset(&SaveBuffer[SaveBufferSize], 0, sizeof(char) * 7);
		game->state = GAME_MAIN_MENU;
	}
}

static void cancel_button(Game *game) {
	game->state = GAME_MAIN_MENU;
}

void game_save_menu(Game *game) {
	int32_t title_fontsize = game->window.y * 0.1f;
	Vector2 title_position = (Vector2) { game->window.x * .5F, game->window.y * .25f };
	text_render(game->font, "Save Game", title_position, TOP_CENTER, title_fontsize, GREEN);

	size_t nb = 2;
	Button buttons[nb];
	buttons[0] = button("Save"  , game->window.x / 2 + 10, game->window.y / 2 + 120, 250, 80, CENTER_LEFT , GRAY, GREEN, GREEN, GRAY, save_button  );
	buttons[1] = button("Cancel", game->window.x / 2 - 10, game->window.y / 2 + 120, 250, 80, CENTER_RIGHT, GRAY, GREEN, GREEN, GRAY, cancel_button);
	static Button *clicked_button = NULL;

	text_render(game->font, SaveBuffer, (Vector2) { .x = game->window.x / 2, .y = game->window.y / 2 }, CENTER_CENTER, 100, WHITE);

	struct timeval t;
	gettimeofday(&t, NULL);
	if (t.tv_usec < 500000)
		text_render(game->font, "_", (Vector2) { .x = game->window.x / 2 + text_measure(game->font, SaveBuffer, 100).x / 2 + 10, .y = game->window.y / 2 }, CENTER_LEFT, 100, WHITE);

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

	int key;
	do {
		key = GetCharPressed();
		if (key >= 32 && key <= 125 && SaveBufferSize < 256)
			SaveBuffer[SaveBufferSize++] = (char)key;
	} while (key > 0);
	if (SaveBufferSize > 0 && IsKeyPressed(KEY_BACKSPACE)) SaveBuffer[--SaveBufferSize] = 0;
	if (IsKeyPressed(KEY_ESCAPE)) game->state = GAME_MAIN_MENU;
}

void game_load_menu(Game *game) {
	text_render(game->font, "Drop a .ckims save file here", (Vector2){ .x = game->window.x * .5f, .y = game->window.y * .5f }, CENTER_CENTER, 100, GREEN);
	if (IsFileDropped()) {
		FilePathList droppedFiles = LoadDroppedFiles();
		if (droppedFiles.count == 1 && IsFileExtension(droppedFiles.paths[0], ".ckims"))
			load(game, droppedFiles.paths[0]);
		UnloadDroppedFiles(droppedFiles);
	}
	if (IsKeyPressed(KEY_ESCAPE)) game->state = GAME_MAIN_MENU;
}
