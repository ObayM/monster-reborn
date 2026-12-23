#include "../decomp.h"

GAME_FN(0x450440, THISCALL, uint32_t, sub_450440, (uint32_t self, uint8_t param)) {
    CALL_THIS(0x450460, self);
    if (param & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
