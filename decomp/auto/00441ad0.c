#include "../decomp.h"

GAME_FN(0x441ad0, THISCALL, void, sub_441ad0, (void *self)) {
    CALL(sub_4880e0, self);
    if (FIELD(uint8_t, self, 0x19) == 0 && FIELD(uint32_t, self, 0x14) == 0) {
        if (CALL(sub_41cec0) == 0) {
            if (CALL_STD(AT_Ritual_ClickTribute) != 0) {
                CALL(sub_43e0a0, self, 0);
            }
        }
    }
}
