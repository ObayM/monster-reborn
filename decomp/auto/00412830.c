#include "../decomp.h"

/* the part of a deque that PopFront touches: the front block, its map slot and the element count.
 * The other fields belong to the rest of the deque and are only cleared here */
typedef struct Deque {
    uint32_t field_00;
    uint32_t block_start;   /* 0x04  first byte of the current block */
    uint32_t block_end;     /* 0x08  one past the last byte of the current block */
    uint32_t cursor;        /* 0x0c  current element */
    uint32_t *map_slot;     /* 0x10  the map entry holding the current block */
    uint32_t field_14;
    uint32_t field_18;
    uint32_t field_1c;
    uint32_t field_20;
    uint32_t map_node;      /* 0x24 */
    uint32_t field_28;
    uint32_t count;         /* 0x2c  elements left in the deque */
} Deque;

/* advances a cursor by 0x14 bytes and rolls over to the next block when exhausted */
GAME_FN(0x412830, THISCALL, uint32_t, Deque_PopFront, (Deque *self)) {
    uint32_t element = self->cursor;
    self->cursor = element + 0x14;
    CALL(SharedRef_PopScene, element);

    if (--self->count != 0 && self->cursor != self->block_end)
        return self->block_end;

    uint32_t *slot = self->map_slot;
    self->map_slot = slot + 1;
    CALL(Mem_Free, *slot);

    if (self->count != 0) {
        uint32_t *next_slot = self->map_slot;
        uint32_t block = *next_slot;
        self->block_start = block;
        self->block_end = block + 0xff0;
        self->cursor = block;
        self->map_slot = next_slot;
        return (uint32_t)next_slot;
    }

    self->block_start = 0;
    self->block_end = 0;
    self->cursor = 0;
    self->map_slot = NULL;
    self->field_14 = 0;
    self->field_18 = 0;
    uint32_t node = self->map_node;
    self->field_1c = 0;
    self->field_20 = 0;
    return CALL(Mem_Free, node);
}
