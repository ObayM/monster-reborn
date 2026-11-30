#include "../decomp.h"

/* calls 0x45bdf0 with a (flag, value) local pair, then calls 0x54a2d0 on the value if the callee left the flag set */
GAME_FN(0x4947a0, THISCALL, void, sub_4947a0, (uint32_t self, uint32_t arg)) {
    struct { char flag; char pad[3]; uint32_t val; } loc;
    loc.flag = (arg != 0);
    loc.val = arg;
    CALL_THIS(0x45bdf0, self, FIELD(uint32_t, self, 8), 1, (uint32_t)&loc);
    if (loc.flag != 0) {
        CALL_CDECL(0x54a2d0, loc.val);
    }
}
