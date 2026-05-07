#ifndef ___CHUNK_c___
#define ___CHUNK_c___
#include "minesweeper.h"

// TODO: rename to cell_index or chunk_cell_index
size_t chunk_index(int32_t x, int32_t y) {
	assert(cell_in_chunk_boundaries(x, y) && ERROR_MESSAGE("Reaching out of bounds"));
	return y * CHUNK_SIZE + x;
}

#define neighbor_index(xo, yo) ((yo) < 0) * CHUNK_NEIGHBOR_NORTH + ((yo) > 0) * CHUNK_NEIGHBOR_SOUTH + ((xo) < 0) * CHUNK_NEIGHBOR_WEST + ((xo) > 0) * CHUNK_NEIGHBOR_EAST

Chunk *chunk_get_neighbor_by_offset(Chunk *chunk, int8_t xo, int8_t yo) {
	assert(-1 <= xo && xo <= 1 && -1 <= yo && yo <= 1 && ERROR_MESSAGE("Chunk is out of reach"));
	return chunk->neighbors[neighbor_index(xo, yo)];
}

void chunk_init(Chunk *chunk, Chunks *chunks, int32_t x, int32_t y) {
	int8_t xo;
	int8_t yo;
	size_t in;

	if (!chunks || !chunk) return;

	chunk->x            = x;
	chunk->y            = y;
	chunk->grid         = chunks;
	chunk->neighbors[0] = chunk;
	chunk->state        = CHUNK_ALIVE;
	for (yo = -1; yo <= 1; yo++) {
		for(xo = -1; xo <= 1; xo++) {
			if (xo || yo) {
				in = neighbor_index(xo, yo);
				chunk->neighbors[in] = chunks_get_chunk(chunk->grid, chunk->x + xo, chunk->y + yo);
				if (chunk->neighbors[in]) // If neighbor exists, then, tell that fucker who I am !!! and bring cookies maybe :)
					chunk->neighbors[in]->neighbors[neighbor_index((~xo) + 1, (~yo) + 1)] = chunk;
			}
		}
	}
	chunk_generate_mines(chunk);
}

void chunk_reset(Chunk *chunk) {
	if (!chunk) return;

	chunk->state                = CHUNK_ALIVE;
	chunk->enumerated           = false;
	chunk->cells_revealed_count = 0;
	memset(chunk->cells, 0, sizeof(*chunk->cells) * CHUNK_SIZE*CHUNK_SIZE);
	chunk_generate_mines(chunk);
	for (int8_t i = 1; i <= 8; i++)
		if (chunk->neighbors[i] && chunk->neighbors[i]->enumerated)
			chunk_numerate_cells(chunk->neighbors[i]);
}

bool chunk_reveal_cell(Chunk* chunk, uint32_t x, uint32_t y) {
	size_t index = chunk_index(x, y);

	if ((chunk->state != CHUNK_DEAD)
	&& !(chunk->cells[index] & CELL_FLAGGED)) {
		if ((chunk->cells[index] & CELL_REVEALED && cell_reveal_neighbors(chunk, x, y)) ||
		    (!(chunk->cells[index] & CELL_REVEALED) && cell_reveal(chunk, x, y))) {
			chunk->state = CHUNK_DEAD;
			return true;
		}
	}
	return false;
}

void chunk_onclick(Chunk* chunk, MouseButton mouse_button, uint32_t x, uint32_t y) {
	if (!chunk) return;

	switch (mouse_button)
	{
	case MOUSE_BUTTON_LEFT: {
		chunk_reveal_cell(chunk, x, y);
	} break;
	case MOUSE_BUTTON_RIGHT: {
		if (!(chunk->cells[chunk_index(x, y)] & CELL_REVEALED))
			chunk->cells[chunk_index(x, y)] ^= CELL_FLAGGED;
	} break;
	default:
		break;
	}
}

void chunk_generate_mines(Chunk *chunk) {
	size_t i;
	size_t j;
	Vector2 pos;
	Vector2 positions[CHUNK_SIZE*CHUNK_SIZE];

	if (!chunk) return;

	// Use a unique seed for each chunk
	srand(chunk->grid->seed ^ (chunk->x * 2) ^ (chunk->y * 2 + 1));
	// Shuffle positions with Fisher-Yates shuffle algorithm https://en.wikipedia.org/wiki/Fisher%E2%80%93Yates_shuffle
	// TODO: find a way to make this more efficient
	for (i = 0; i < CHUNK_SIZE*CHUNK_SIZE; i++)
		positions[i] = (Vector2){ i % CHUNK_SIZE, i / CHUNK_SIZE };
	for (i = CHUNK_SIZE*CHUNK_SIZE - 1; i > 0; i--) {
		j = rand() % (i + 1);
		if (j != i) {
			pos = positions[i];
			positions[i] = positions[j];
			positions[j] = pos;
		}
	}
	// Place a somewhat random amount of mines
	chunk->mines_count = rand() % 6 + 7; // hehe
	for (i = 0; i < chunk->mines_count; i++)
		chunk->cells[chunk_index(positions[i].x, positions[i].y)] = CELL_MINE;
}

void chunk_numerate_cells(Chunk *chunk) {
	int8_t xo;
	int8_t yo;
	size_t x;
	size_t y;

	if (!chunk) return;

	// generate any missing neighboring chunks
	for (yo = -1; yo <= 1; yo++)
		for (xo = -1; xo <= 1; xo++)
			if (!chunk_get_neighbor_by_offset(chunk, xo, yo))
				chunks_new_chunk(chunk->grid, chunk->x + xo, chunk->y + yo);
	chunk->enumerated = true;
	for (y = 0; y < CHUNK_SIZE; y++) {
		for (x = 0; x < CHUNK_SIZE; x++) {
			if ((chunk->cells[chunk_index(x, y)] & 0xF) != CELL_MINE)
				chunk->cells[chunk_index(x, y)] = (chunk->cells[chunk_index(x, y)] & 0xF0) | cell_count_mines(chunk, x, y);
		}
	}
}

#ifdef DEBUG
void chunk_log(Chunk *chunk) {
	size_t x;
	size_t y;

	if (!chunk) return;

	printf("[Chunk] Info: [%d,%d]\n[Chunk] State %d\n[Chunk] Mines count: %d\n[Chunk] Cells revealed: %d\n[Chunk] Grid [0x%p]\n", chunk->x, chunk->y, chunk->state, chunk->mines_count, chunk->cells_revealed_count, chunk->grid);
	printf("[Chunk] Neighbors:\n");
	for (x = 0; x <= 8; x++) {
		if (chunk->neighbors[x])
			printf("  %p[ % 3d , % 3d ]\n", chunk->neighbors[x], chunk->neighbors[x]->x, chunk->neighbors[x]->y);
		else
			printf("  %p\n", chunk->neighbors[x]);
	}
	for (y = 0; y < CHUNK_SIZE; y++) {
		for (x = 0; x < CHUNK_SIZE; x++) printf("+---");
		printf("+\n");
		for (x = 0; x < CHUNK_SIZE; x++)
			printf("|%c%c%c",
			      (chunk->cells[chunk_index(x, y)] & 0xF) == CELL_MINE ? 'X' : ' ',
			      (chunk->cells[chunk_index(x, y)] & CELL_FLAGGED) ? 'F' : ' ',
			      (chunk->cells[chunk_index(x, y)] & 0xF) ? (chunk->cells[chunk_index(x, y)] & 0xF) + '0' : ' ');
		printf("|\n");
	}
	for (x = 0; x < CHUNK_SIZE; x++) printf("+---");
	printf("+\n");
}
#endif // DEBUG

#endif // ___CHUNK_c___