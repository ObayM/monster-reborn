#include "../types/scene_stack.h"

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
