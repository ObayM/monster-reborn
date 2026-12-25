#include "../decomp.h"

/* per-frame check: if flag at 0x19 and field 0x14 are clear and 0x41cec0 returns 0, call 0x43e0a0(0) when Discard_Step returns nonzero */
GAME_FN(0x4415e0, THISCALL, void, sub_4415e0, (void *self)) {
    CALL(sub_4880e0, self);
    if (FIELD(uint8_t, self, 0x19) == 0 && FIELD(uint32_t, self, 0x14) == 0) {
        if (CALL(sub_41cec0) == 0) {
            if (CALL(Discard_Step) != 0) {
                CALL(sub_43e0a0, self, 0);
            }
        }
    }
}
