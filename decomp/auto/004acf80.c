#include "../pixels.h"

/* std::map-style iterator decrement: *self is a tree node pointer, moved to the previous node */
GAME_FN(0x4acf80, THISCALL, uint32_t, SurfaceSet_IterPrev, (uint32_t *self)) {
    uint32_t lock[2];
    uint32_t *node;
    CALL(CritSec_Enter, &lock[0]);
    node = (uint32_t *)*self;
    if (node[4] == 0 && ((uint32_t *)node[1])[1] == (uint32_t)node) {
        *self = node[2];
    } else if (node[0] != Surface_RegistryNil) {
        uint32_t *down = (uint32_t *)node[0];
        uint32_t next;
        CALL(CritSec_Enter, &lock[0]);
        next = down[2];
        while (next != Surface_RegistryNil) {
            down = (uint32_t *)next;
            next = down[2];
        }
        CALL_THIS(AT_CritSec_Leave, &lock[0]);
        *self = (uint32_t)down;
    } else {
        uint32_t *parent = (uint32_t *)node[1];
        if (*self == parent[0]) {
            do {
                *self = (uint32_t)parent;
                parent = (uint32_t *)parent[1];
            } while (*self == parent[0]);
        }
        *self = (uint32_t)parent;
    }
    return CALL_THIS(AT_CritSec_Leave, &lock[0]);
}
