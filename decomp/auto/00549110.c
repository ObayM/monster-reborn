#include "../decomp.h"

GAME_FN(0x549110, THISCALL, uint32_t, sub_549110, (uint32_t self, uint32_t flag)) {
    CALL_THIS(0x549130, self);
    if ((flag & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
