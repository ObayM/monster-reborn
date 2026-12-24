#include "../decomp.h"

/* calls the base cleanup and, if bit 0 is set, the derived/extra destructor step; returns self */
GAME_FN(0x54b370, THISCALL, uint32_t, sub_54b370, (uint32_t self, uint32_t param_2)) {
    CALL_THIS(0x54b510, self);
    if (param_2 & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
