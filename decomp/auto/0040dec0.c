#include "../decomp.h"

/* destructor-like cleanup; if the low flag bit is set, also frees self */
GAME_FN(0x40dec0, THISCALL, uint32_t, sub_40dec0, (uint32_t self, uint8_t flags)) {
    CALL(sub_40dee0, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
