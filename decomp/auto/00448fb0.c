#include "../types/std.h"

/* the deleting destructor of a shared reference node: runs the destructor and, if bit 0 of
 * flags is set, releases the node's own storage */
GAME_FN(0x448fb0, THISCALL, uint32_t, SharedRef_DeletePanel, (SharedRef *self, uint32_t flags)) {
    CALL(SharedRef_DestructPanel, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
