/* Deque of screen entries */
#include "../types/scene_stack.h"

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

/* constructs a 16-byte object by zeroing its four words */
typedef struct ZeroObj ZeroObj;

struct ZeroObj {
    uint32_t f0; /* 0x00 */
    uint32_t f4; /* 0x04 */
    uint32_t f8; /* 0x08 */
    uint32_t fc; /* 0x0c */
};
_Static_assert(offsetof(ZeroObj, f0) == 0 && offsetof(ZeroObj, f4) == 4 &&
               offsetof(ZeroObj, f8) == 8 && offsetof(ZeroObj, fc) == 0xc, "ZeroObj");

GAME_FN(0x4137b0, THISCALL, ZeroObj *, Deque_ConstructIterator, (ZeroObj *self)) {
    self->f0 = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->fc = 0;
    return self;
}

/* fills a small iterator-like object from a counter and a pointer to the current position */
typedef struct Obj Obj;

struct Obj {
    uint32_t field00; /* 0x00 */
    uint32_t field04; /* 0x04 */
    uint32_t field08; /* 0x08 */
    uint32_t field0c; /* 0x0c */
};
_Static_assert(offsetof(Obj, field00) == 0 && offsetof(Obj, field04) == 4 &&
               offsetof(Obj, field08) == 8 && offsetof(Obj, field0c) == 0xc, "Obj");

GAME_FN(0x4137c0, THISCALL, Obj *, Deque_InitIterator, (Obj *self, uint32_t a, uint32_t *b)) {
    self->field00 = *b;
    uint32_t limit = *b + 0xff0;
    self->field0c = (uint32_t)b;
    self->field04 = limit;
    self->field08 = a;
    return self;
}

/* Appends one 20-byte element to a block-based deque using 0xff0-byte blocks. */
GAME_FN(0x55cd40, THISCALL, uint32_t, Deque_PushBack, (SceneDeque *self, SceneEntry *source)) {
    DequeCursor cursor;

    if (self->count != 0) {
        SceneEntry *place = self->last.at;
        SceneEntry *block_end = self->last.block_end;
        if (place != block_end) {
            self->last.at = place + 1;
            if (self->last.at != block_end) {
                CALL(SceneEntry_Copy, place, source);
                uint32_t count = self->count + 1;
                self->count = count;
                return count;
            }
            CALL(SceneEntry_Copy, place, source);
            goto new_block_after_copy;
        }
    }

new_block: {
    SceneEntry *node = (SceneEntry *)CALL(Mem_Alloc, 0xff0);
    if (self->count == 0) {
        self->map_size = 2;
        SceneEntry **fresh_map = (SceneEntry **)CALL(Mem_Alloc, 8);
        self->map = fresh_map;
        fresh_map[1] = node;
        CALL(Deque_InitIterator, &cursor, node + 102, fresh_map + 1);   /* the middle of the block */
        self->first.block = cursor.block;
        self->first.block_end = cursor.block_end;
        self->first.at = cursor.at;
        self->first.map = cursor.map;
        self->last.block = cursor.block;
        self->last.block_end = cursor.block_end;
        self->last.at = cursor.at;
        self->last.map = cursor.map;
        goto place_element;
    }
    SceneEntry **last_slot = (SceneEntry **)((uint8_t *)self->map + self->map_size * 4 - 4);
    if (self->last.map < last_slot) {
        SceneEntry **slot = self->last.map + 1;
        self->last.map = slot;
        *slot = node;
        CALL(Deque_InitIterator, &cursor, node, slot);
        self->last.block = cursor.block;
        self->last.block_end = cursor.block_end;
        self->last.at = cursor.at;
        self->last.map = cursor.map;
        goto place_element;
    }
    int32_t diff = (int32_t)((uint8_t *)self->last.map - (uint8_t *)self->first.map);
    uint32_t used = (uint32_t)((diff >> 2) + 1);
    SceneEntry **grown_map = (SceneEntry **)CALL(Deque_GrowMap, self, used * 2);
    SceneEntry **slot = (SceneEntry **)((uint8_t *)grown_map + used * 4);
    *slot = node;
    CALL(Deque_InitIterator, &cursor, self->first.at, grown_map);
    self->first.block = cursor.block;
    self->first.block_end = cursor.block_end;
    self->first.at = cursor.at;
    self->first.map = cursor.map;
    SceneEntry *grown_node = *slot;
    self->last.block = grown_node;
    self->last.block_end = grown_node + 204;
    self->last.at = node;
    self->last.map = slot;
    goto place_element;
}

new_block_after_copy: {
    SceneEntry *node = (SceneEntry *)CALL(Mem_Alloc, 0xff0);
    if (self->count == 0) {
        /* unreachable: the element is only placed first when count is not 0 */
        self->map_size = 2;
        SceneEntry **fresh_map = (SceneEntry **)CALL(Mem_Alloc, 8);
        self->map = fresh_map;
        fresh_map[1] = node;
        CALL(Deque_InitIterator, &cursor, node + 102, fresh_map + 1);
        self->first.block = cursor.block;
        self->first.block_end = cursor.block_end;
        self->first.at = cursor.at;
        self->first.map = cursor.map;
        self->last.block = cursor.block;
        uint32_t count = self->count + 1;
        self->last.block_end = cursor.block_end;
        self->count = count;
        self->last.at = cursor.at;
        self->last.map = cursor.map;
        return count;
    }
    SceneEntry **last_slot = (SceneEntry **)((uint8_t *)self->map + self->map_size * 4 - 4);
    if (self->last.map < last_slot) {
        SceneEntry **slot = self->last.map + 1;
        self->last.map = slot;
        *slot = node;
        CALL(Deque_InitIterator, &cursor, node, slot);
        self->last.block = cursor.block;
        self->last.block_end = cursor.block_end;
        self->last.at = cursor.at;
        self->last.map = cursor.map;
        uint32_t count = self->count + 1;
        self->count = count;
        return count;
    }
    int32_t diff = (int32_t)((uint8_t *)self->last.map - (uint8_t *)self->first.map);
    uint32_t used = (uint32_t)((diff >> 2) + 1);
    SceneEntry **grown_map = (SceneEntry **)CALL(Deque_GrowMap, self, used * 2);
    SceneEntry **slot = (SceneEntry **)((uint8_t *)grown_map + used * 4);
    *slot = node;
    CALL(Deque_InitIterator, &cursor, self->first.at, grown_map);
    self->first.block = cursor.block;
    self->first.block_end = cursor.block_end;
    self->first.at = cursor.at;
    self->first.map = cursor.map;
    SceneEntry *grown_node = *slot;
    self->last.block = grown_node;
    uint32_t count = self->count + 1;
    self->last.block_end = grown_node + 204;
    self->count = count;
    self->last.at = node;
    self->last.map = slot;
    return count;
}

place_element: {
    SceneEntry *place = self->last.at;
    self->last.at = place + 1;
    CALL(SceneEntry_Copy, place, source);
    uint32_t count = self->count + 1;
    self->count = count;
    return count;
}
}

typedef struct BufferList BufferList;

struct BufferList {
    uint32_t pad00; /* 0x00 */
    uint32_t p04;   /* 0x04 */
    uint32_t p08;   /* 0x08 */
    uint32_t p0c;   /* 0x0c */
    uint32_t p10;   /* 0x10 */
    uint32_t p14;   /* 0x14 */
    uint32_t p18;   /* 0x18 */
    uint32_t p1c;   /* 0x1c */
    uint32_t p20;   /* 0x20 */
    uint32_t p24;   /* 0x24 */
    uint32_t p28;   /* 0x28 */
    uint32_t p2c;   /* 0x2c */
};
_Static_assert(offsetof(BufferList, p04) == 0x04 && offsetof(BufferList, p08) == 0x08 &&
               offsetof(BufferList, p0c) == 0x0c && offsetof(BufferList, p10) == 0x10 &&
               offsetof(BufferList, p14) == 0x14 && offsetof(BufferList, p18) == 0x18 &&
               offsetof(BufferList, p1c) == 0x1c && offsetof(BufferList, p20) == 0x20 &&
               offsetof(BufferList, p24) == 0x24 && offsetof(BufferList, p28) == 0x28 &&
               offsetof(BufferList, p2c) == 0x2c, "BufferList");

/* allocates a 0xff0-byte buffer and appends it to the object's pointer array, growing the array when full */
GAME_FN(0x55d010, THISCALL, uint32_t, Deque_AddBlock, (BufferList *self)) {
    uint32_t block = CALL(Mem_Alloc, 0xff0u);

    if (self->p2c == 0) {
        self->p28 = 2;
        uint32_t map = CALL(Mem_Alloc, 8u);
        self->p24 = map;
        FIELD(uint32_t, map, 4) = block;
        uint32_t slot = self->p24 + 4;
        uint32_t end = block + 0xff0;
        uint32_t mid = block + 0x7f8;
        self->p14 = block;
        self->p04 = block;
        self->p18 = end;
        self->p08 = end;
        self->p1c = mid;
        self->p0c = mid;
        self->p20 = slot;
        self->p10 = slot;
        return slot;
    }

    {
        uint32_t cur = self->p20;
        uint32_t last = self->p24 + self->p28 * 4u - 4u;
        if (cur < last) {
            uint32_t nxt = cur + 4;
            self->p20 = nxt;
            FIELD(uint32_t, nxt, 0) = block;
            uint32_t slot = self->p20;
            uint32_t val = FIELD(uint32_t, slot, 0);
            self->p14 = val;
            self->p18 = val + 0xff0;
            self->p1c = block;
            self->p20 = slot;
            return slot;
        }
    }

    {
        int32_t count = ((int32_t)(self->p20 - self->p10) >> 2) + 1;
        uint32_t slots2 = (uint32_t)count * 2u;
        int32_t bytes = (int32_t)(slots2 * 4u);
        if (bytes < 0)
            bytes = 0;
        uint32_t newbase = CALL(Mem_Alloc, (uint32_t)bytes);
        uint32_t middle = newbase + ((slots2 >> 2) * 4u);
        uint32_t old_begin = self->p10;
        uint32_t src = old_begin;
        uint32_t stop = self->p20 + 4;
        uint32_t dst = middle;
        if (src != stop) {
            do {
                uint32_t val = FIELD(uint32_t, src, 0);
                src += 4;
                FIELD(uint32_t, dst, 0) = val;
                dst += 4;
            } while (src != stop);
        }
        uint32_t oldbase = self->p24;
        CALL(Mem_Free, oldbase);
        self->p24 = newbase;
        self->p28 = (uint32_t)count * 2u;
        uint32_t newslot = middle + (uint32_t)count * 4u;
        FIELD(uint32_t, newslot, 0) = block;
        uint32_t saved0c = self->p0c;
        uint32_t first = FIELD(uint32_t, middle, 0);
        self->p04 = first;
        self->p08 = first + 0xff0;
        self->p0c = saved0c;
        self->p10 = middle;
        uint32_t newbuf = FIELD(uint32_t, newslot, 0);
        self->p14 = newbuf;
        self->p18 = newbuf + 0xff0;
        self->p1c = block;
        self->p20 = newslot;
        return newslot;
    }
}

/* Frees the back block of the deque; with nothing left in it the whole deque is emptied and freed. */
GAME_FN(0x55d170, THISCALL, void, Deque_DropBackBlock, (SceneDeque *self)) {
    SceneEntry **slot = self->last.map;
    self->last.map = slot - 1;
    CALL(Mem_Free, *slot);
    if (self->count == 0) {
        if (self->first.map == self->last.map)
            CALL(Mem_Free, *self->first.map);
        self->first.block = 0;
        self->first.block_end = 0;
        self->first.at = 0;
        self->first.map = 0;
        self->last.block = 0;
        self->last.block_end = 0;
        self->last.at = 0;
        self->last.map = 0;
        CALL(Mem_Free, self->map);
        return;
    }
    uint32_t block = (uint32_t)*self->last.map;
    self->last.block = (SceneEntry *)block;
    self->last.block_end = (SceneEntry *)(block + 0xff0);
    self->last.at = (SceneEntry *)(block + 0xff0);
}

/* Grows a deque's block map: allocates a bigger one, copies the block pointers the cursors
 * still span, and returns the middle slot for the caller to fill with a fresh block */
GAME_FN(0x55d200, THISCALL, uint32_t, Deque_GrowMap, (SceneDeque *self, uint32_t map_size))
{
    uint32_t bytes = map_size * 4;
    if ((int32_t)bytes < 0)
        bytes = 0;
    SceneEntry **map = (SceneEntry **)CALL(Mem_Alloc, bytes);
    SceneEntry **middle = map + (map_size >> 2);

    SceneEntry **src = self->first.map;
    SceneEntry **end = self->last.map + 1;
    for (SceneEntry **dst = middle; src != end; src++, dst++)
        *dst = *src;

    CALL(Mem_Free, self->map);
    self->map = map;
    self->map_size = map_size;
    return (uint32_t)middle;
}

/* Advances a block cursor by index elements, moving to another 0xff0-byte block when it
 * runs past the end (or the start) of the current one */
GAME_FN(0x55d270, THISCALL, uint32_t, Deque_Seek, (DequeCursor *self, uint32_t index))
{
    SceneEntry *pos = self->at + index;
    int32_t slot = (int32_t)(pos - self->block);

    uint32_t blocks;
    uint32_t result = 0;
    if (slot >= 0) {
        blocks = (uint32_t)slot / 204;
        result = (uint32_t)slot * 0xa0a0a0a1;   /* the odd product is what the original returns here */
    } else {
        uint32_t distance = 203u - (uint32_t)slot;
        blocks = 0u - distance / 204u;
    }

    if (blocks == 0) {
        self->at = pos;
        return result;
    }

    self->map += blocks;
    self->block = *self->map;
    self->block_end = self->block + 204;    /* 204 entries fill a 0xff0-byte block */
    self->at = self->block + ((uint32_t)slot - blocks * 204);
    return (uint32_t)self->at;
}
