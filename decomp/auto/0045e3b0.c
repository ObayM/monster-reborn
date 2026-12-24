#include "../decomp.h"

/* constructor/finalizer wrapper: runs init then, if flag bit 0 set, destroys via 0x54a2d0 */
GAME_FN(0x45e3b0, THISCALL, uint32_t, sub_45e3b0, (void *self, uint32_t flag)) {
    CALL_THIS(0x44d3e0, self);
    if (flag & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return (uint32_t)self;
}
