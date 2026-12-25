#include "../types/std.h"

GAME_FN(0x486240, THISCALL, uint32_t, SharedRef_DeleteMessageBox, (SharedRef *self, uint8_t flags)) {
    CALL(SharedRef_DestructMessageBox, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
