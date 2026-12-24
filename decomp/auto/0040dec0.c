#include "../decomp.h"

/* destructor-like cleanup; if the low flag bit is set, also frees self */
GAME_FN(0x40dec0, THISCALL, uint32_t, sub_40dec0_40dec0, (uint32_t self, uint8_t flags)) {
    CALL_THIS(0x40dee0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
