#include "../decomp.h"

/* calls base init, then frees the object if the low flag bit is set */
GAME_FN(0x549310, THISCALL, uint32_t, sub_549310, (uint32_t self, uint32_t flag)) {
    CALL_THIS(0x549330, self);
    if (flag & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
