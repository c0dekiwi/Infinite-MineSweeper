#ifndef ___CELL_c___
#define ___CELL_c___
#include "minesweeper.h"

// Oops I blew up the stack :)
// 360ish recursive calls to this function xD
/*
bool cell_reveal(Chunk *chunk, int32_t x, int32_t y) {
	if (!chunk) return false;

	if (!cell_in_chunk_boundaries(x, y)) {
		return cell_reveal(chunk_get_neighbor(chunk, (x < 0) * -1 + (x >= CHUNK_SIZE), (y < 0) * -1 + (y >= CHUNK_SIZE)), (x + CHUNK_SIZE) % CHUNK_SIZE, (y + CHUNK_SIZE) % CHUNK_SIZE);
	}

	if (!chunk->enumerated) chunk_numerate_cells(chunk);

	if (chunk->cells[chunk_index(x, y)] & CELL_REVEALED || chunk->cells[chunk_index(x, y)] & CELL_FLAGGED) return false;
	bool retval = false;
	chunk->cells[chunk_index(x, y)] ^= CELL_REVEALED;
	chunk->cells_revealed_count++;
	if ((chunk->cells[chunk_index(x, y)] & 0xF) == CELL_MINE)
		return true;
	if ((chunk->cells[chunk_index(x, y)] & 0xF) == CELL_EMPTY)
		for (int8_t yo = -1; yo <= 1; yo++)
			for (int8_t xo = -1; xo <= 1; xo++)
				if (cell_reveal(chunk, x + xo, y + yo))
					retval = true;
	return retval;
}
*/
// Note : I just realised (because yes, for some unknown to god reason I didn't think about it before) that what I need is a flood fill algorithm... That makes everything so much easier.
// Note2: This fonction is now obsolete but I'll keep it as a reminder to not use infinite depth recursion

// FIFO
struct CellRevealQ {
	Chunk              *chunk;
	int32_t             x;
	int32_t             y;
	struct CellRevealQ *next;
};

static bool cellreveal_queue_push(struct CellRevealQ **last, Chunk *chunk, int32_t x, int32_t y) {
	struct CellRevealQ *q;

	if (!last) return false;

	q = malloc(sizeof(*q));
	if (!q) return false;
	if (!cell_in_chunk_boundaries(x, y)) {
		q->chunk = chunk_get_neighbor_by_offset(chunk, (x < 0) * -1 + (x >= CHUNK_SIZE), (y < 0) * -1 + (y >= CHUNK_SIZE));
		q->x     = (x + CHUNK_SIZE) % CHUNK_SIZE;
		q->y     = (y + CHUNK_SIZE) % CHUNK_SIZE;
		assert(q->chunk && ERROR_MESSAGE("No neighbor"));
		if (q->chunk->state != CHUNK_ALIVE) {
			free(q);
			return true;
		}
	} else {
		q->chunk = chunk;
		q->x     = x;
		q->y     = y;
	}
	q->next  = NULL;
	assert(cell_in_chunk_boundaries(q->x, q->y) && ERROR_MESSAGE("How tf ?!?!!"));

	q->chunk->cells[chunk_index(q->x, q->y)] ^= CELL_QUEUED;
	if (*last) (*last)->next = q;
	*last = q;

	return true;
}

static bool cellreveal_queue_pop(struct CellRevealQ **first) {
	struct CellRevealQ *f;

	if (!first) return false;

	(*first)->chunk->cells[chunk_index((*first)->x, (*first)->y)] ^= CELL_QUEUED;
	f = (*first)->next;
	free(*first);
	*first = f;

	return true;
}

bool cell_reveal(Chunk *chunk, int32_t x, int32_t y) {
	struct CellRevealQ *Qfirst;
	struct CellRevealQ *Qlast;
	Cell current_cell;
	Cell neighbor_cell;
	int8_t xo;
	int8_t yo;
	bool retval;

	if (!chunk || chunk->state != CHUNK_ALIVE) return false;

	Qfirst = NULL;
	cellreveal_queue_push(&Qfirst, chunk, x, y);
	Qlast = Qfirst;
	retval = false;

	while (Qfirst) {
		if (!Qfirst->chunk->enumerated) chunk_numerate_cells(Qfirst->chunk);
		current_cell = Qfirst->chunk->cells[chunk_index(Qfirst->x, Qfirst->y)];

		if (!(current_cell & CELL_REVEALED)) {
			Qfirst->chunk->cells[chunk_index(Qfirst->x, Qfirst->y)] ^= CELL_REVEALED;
			if (++Qfirst->chunk->cells_revealed_count == CHUNK_SIZE*CHUNK_SIZE - Qfirst->chunk->mines_count) {
				Qfirst->chunk->state = CHUNK_COMPLETE;
				for (uint32_t i = 0; i < CHUNK_SIZE*CHUNK_SIZE; i++)
					if ((Qfirst->chunk->cells[i] & 0xFF) == CELL_MINE)
						Qfirst->chunk->cells[i] |= CELL_FLAGGED;
			}
		}

		if ((current_cell & 0xF) == CELL_MINE) {
			retval = true;
			Qfirst->chunk->state = CHUNK_DEAD;
		}
		else if ((current_cell & 0xF) == CELL_EMPTY) {
			for (yo = -1; yo <= 1; yo++) {
				for (xo = -1; xo <= 1; xo++) {
					if (!xo && !yo) continue;
					neighbor_cell = cell_get_neighbor(Qfirst->chunk, Qfirst->x, Qfirst->y, xo, yo);
					assert(!(neighbor_cell & CELL_UNREACHABLE) && ERROR_MESSAGE("Queue element's neighbor unreachable ?!"));
					if (!(neighbor_cell & CELL_QUEUED)
					&&  !(neighbor_cell & CELL_REVEALED)
					&&  !(neighbor_cell & CELL_FLAGGED)) {
						if (!cellreveal_queue_push(&Qlast, Qfirst->chunk, Qfirst->x + xo, Qfirst->y + yo)) {
							TraceLog(LOG_ERROR, "[ALERT] /!\\ ALERT MALLOC FAILED WE'RE ALL GONNA DIE!!!!!!!!!! /!\\\n");
							assert(false && "[ALERT] /!\\ ALERT MALLOC FAILED WE'RE ALL GONNA DIE!!!!!!!!!! /!\\\n");
						}
					}
				}
			}
		}
		do { cellreveal_queue_pop(&Qfirst); } while (Qfirst && Qfirst->chunk->state == CHUNK_DEAD);
	}
	return retval;
}

bool cell_reveal_neighbors(Chunk *chunk, int32_t x, int32_t y) {
	bool retval;
	uint8_t flagged_neighbors;
	int8_t xo;
	int8_t yo;

	retval = false;
	if (!chunk
	||  !cell_in_chunk_boundaries(x, y) // Return false because I haven't revealed any mines, technically...
	||  !(chunk->cells[chunk_index(x, y)] & CELL_REVEALED)) return retval;

	flagged_neighbors = 0;
	for (yo = -1; yo <= 1; yo++)
		for (xo = -1; xo <= 1; xo++)
			flagged_neighbors += !!(cell_get_neighbor(chunk, x, y, xo, yo) & CELL_FLAGGED);

	if (flagged_neighbors == (chunk->cells[chunk_index(x, y)] & 0xF)) {
		for (yo = -1; yo <= 1; yo++) {
			for (xo = -1; xo <= 1; xo++) {
				Cell neighbor_cell = cell_get_neighbor(chunk, x, y, xo, yo);
				if (!(neighbor_cell & CELL_UNREACHABLE)
				&&  !(neighbor_cell & CELL_REVEALED)
				&&  !(neighbor_cell & CELL_FLAGGED)) {
					if (cell_reveal(chunk, x + xo, y + yo)) // if revealed a mine
						retval = true;
				}
			}
		}
	}
	return retval;
}

Cell cell_get_neighbor(Chunk *chunk, int32_t x, int32_t y, int8_t xo, int8_t yo) {
	if (!chunk || (!xo && !yo) || !(-1 <= xo && xo <= 1) || !(-1 <= yo && yo <= 1)) return CELL_UNREACHABLE;

	if (cell_in_chunk_boundaries(x + xo, y + yo))
		return chunk->cells[chunk_index(x + xo, y + yo)];
	else {
		chunk = chunk_get_neighbor_by_offset(chunk, xo * !cell_in_chunk_boundaries(x + xo, y), yo * !cell_in_chunk_boundaries(x, y + yo));
		if (!chunk) return CELL_UNREACHABLE;
		return chunk->cells[chunk_index((x + xo + CHUNK_SIZE) % CHUNK_SIZE, (y + yo + CHUNK_SIZE) % CHUNK_SIZE)];
	}
}

// x and y need to satisfy cell_in_chunk_bondaries(x, y) otherwise behavior undefined
size_t cell_count_mines(Chunk *chunk, int32_t x, int32_t y) {
	size_t count;
	int8_t xo;
	int8_t yo;
	Cell neighbor_cell;

	if (!chunk) return 0;

	count = 0;
	for (yo = -1; yo <= 1; yo++) {
		for (xo = -1; xo <= 1; xo++) {
			neighbor_cell = cell_get_neighbor(chunk, x, y, xo, yo);
			count += !(neighbor_cell & CELL_UNREACHABLE) && (neighbor_cell & 0xF) == CELL_MINE;
		}
	}
	return count;
}

#endif // ___CELL_c___