#include "../decomp.h"

/* calls Vec8_InsertN with a (flag, value) local pair, then calls 0x54a2d0 on the value if the callee left the flag set */
GAME_FN(0x4947a0, THISCALL, void, sub_4947a0, (uint32_t self, uint32_t arg)) {
    struct { char flag; char pad[3]; uint32_t val; } loc;
    loc.flag = (arg != 0);
    loc.val = arg;
    CALL(Vec8_InsertN, self, FIELD(uint32_t, self, 8), 1, (uint32_t)&loc);
    if (loc.flag != 0) {
        CALL(sub_54a2d0, loc.val);
    }
}
