#include "../decomp.h"

/* calls 0x45bdf0 on this->field8 with a flag (arg != 0); if the callee leaves the flag set, calls 0x54a2d0(arg) */
GAME_FN(0x566500, THISCALL, void, sub_566500_566500, (void *self, int arg)) {
    struct { char flag; char pad[3]; int val; } loc;
    loc.flag = (arg != 0);
    loc.val = arg;
    CALL_THIS(0x45bdf0, self, FIELD(uint32_t, self, 8), 1, &loc);
    if (loc.flag != 0) {
        CALL_CDECL(0x54a2d0, loc.val);
    }
}
