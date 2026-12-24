#include "../decomp.h"

GAME_FN(0x441ad0, THISCALL, void, sub_441ad0, (void *self)) {
    CALL_THIS(0x4880e0, self);
    if (FIELD(uint8_t, self, 0x19) == 0 && FIELD(uint32_t, self, 0x14) == 0) {
        if (CALL_CDECL(0x41cec0) == 0) {
            if (CALL_STD(0x5995e0) != 0) {
                CALL_THIS(0x43e0a0, self, 0);
            }
        }
    }
}
