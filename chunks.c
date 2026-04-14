#ifndef ___CHUNKS_c___
#define ___CHUNKS_c___
#include "minesweeper.h"

Chunk *chunks_get_chunk(Chunks *chunks, int32_t x, int32_t y) {
	size_t i;

	if (!chunks) return NULL;

	for (i = 0; i < chunks->count; i++) {
		if ((chunks->chunks[i])->x == x && (chunks->chunks[i])->y == y)
			return chunks->chunks[i];
	}
	return NULL;
}

Chunk *chunks_new_chunk(Chunks *chunks, int32_t x, int32_t y) {
	void *t;

	if (!chunks) return NULL;

	if (chunks->count >= chunks->capacity) {
		t = calloc(!chunks->capacity * 128 + chunks->capacity + (chunks->capacity >> 1) + 1, sizeof(chunks->chunks[0]));
		assert(t != NULL && ERROR_MESSAGE("Chunk resizing failed"));
		chunks->capacity = !chunks->capacity * 128 + chunks->capacity + (chunks->capacity >> 1);
		memcpy(t, chunks->chunks, chunks->count * sizeof(chunks->chunks[0]));
		free(chunks->chunks);
		chunks->chunks = t;
	}
	t = calloc(1, sizeof(**chunks->chunks));
	assert(t && ERROR_MESSAGE("New chunk allocation failed"));
	chunk_init(t, chunks, x, y);
	chunks->chunks[chunks->count++] = t;
	return t;
}

#endif // ___CHUNKS_c___