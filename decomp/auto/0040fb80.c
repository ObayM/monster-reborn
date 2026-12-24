#include "../decomp.h"

GAME_FN(0x40fb80, THISCALL, void *, sub_40fb80, (void *self, uint32_t param_2)) {
    *(uint32_t *)self = 0x5da5f4;
    CALL_CDECL(0x494000, self);
    if (((uint8_t)param_2 & 1) != 0) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
