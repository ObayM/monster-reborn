#include "../decomp.h"

/* resets a holder: frees old object (via 0x54a2d0), allocates 0x100 bytes and constructs into it */
GAME_FN(0x55c020, THISCALL, void, sub_55c020_55c020, (uint8_t *self)) {
    uint8_t flag = FIELD(uint8_t, self, 0);
    FIELD(uint8_t, self, 0) = 0;
    if (flag != 0) {
        uint32_t old = FIELD(uint32_t, self, 4);
        FIELD(uint32_t, self, 4) = 0;
        CALL_CDECL(0x54a2d0, old);
    } else {
        FIELD(uint32_t, self, 4) = 0;
    }
    uint32_t mem = CALL_CDECL(0x54a1d0, 0x100);
    if (mem != 0) {
        uint32_t obj = CALL_THIS(0x558bf0, mem);
        FIELD(uint32_t, self, 4) = obj;
        FIELD(uint8_t, self, 0) = 1;
        return;
    }
    FIELD(uint8_t, self, 0) = 1;
    FIELD(uint32_t, self, 4) = 0;
}
