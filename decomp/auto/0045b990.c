#include "../decomp.h"

/* calls 0x45bdf0 on this with this->field8, 1 and a flag byte; if the flag is set, calls 0x54a2d0 with the second argument */
GAME_FN(0x45b990, THISCALL, void, sub_45b990_45b990, (uint32_t self, uint32_t flag, uint32_t arg)) {
    CALL_THIS(0x45bdf0, self, FIELD(uint32_t, self, 8), 1, (uint32_t)&flag);
    if ((uint8_t)flag != 0) {
        CALL_CDECL(0x54a2d0, arg);
    }
}
