#include "minesweeper.h"
#include <stdio.h>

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

int save(Game *game, const char *filepath) {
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

int load(Game *game, const char *filepath) {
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
	printf("Cap: %zu\n", game->chunks->capacity);
	printf("Chunks: 0x%p\n", game->chunks->chunks);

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
		chunk_log(chunk);
	}

	fclose(file);

	return 0;
}
