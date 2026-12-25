#include "../types/scene_stack.h"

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
