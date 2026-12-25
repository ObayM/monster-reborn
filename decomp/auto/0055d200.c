#include "../types/scene_stack.h"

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
