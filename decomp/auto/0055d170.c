#include "../types/scene_stack.h"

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
