#include "../types/std.h"

/* calls base init; if flag bit 0 is set, releases the object; returns this */
GAME_FN(0x41cd30, THISCALL, uint32_t, SharedRef_DeleteTextStyle, (SharedRef *self, uint8_t flags)) {
    CALL(SharedRef_DestructTextStyle, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
