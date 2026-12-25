#include "../decomp.h"

/* the deleting destructor of the notice window: runs the destructor and, if bit 0 of
 * flags is set, releases the object's storage */
GAME_FN(0x449070, THISCALL, uint32_t, SharedRef_DeleteCardGrid, (uint32_t *self, uint32_t flags)) {
    CALL(SharedRef_DestructNoticeWindow, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
