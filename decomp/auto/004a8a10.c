#include "../decomp.h"

/* sets flags at +0x1c/+0x1d, and if the object at +8 exists, calls the sub-object virtuals and its two COM-style methods */
GAME_FN(0x4a8a10, THISCALL, void, Display_ReleaseSurfaces, (uint8_t *self)) {
    FIELD(uint8_t, self, 0x1c) = 1;
    FIELD(uint8_t, self, 0x1d) = 0;
    if (FIELD(uint32_t, self, 0x8) != 0) {
        uint32_t vt = FIELD(uint32_t, self, 0xa0);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x5c), self + 0xa0);
        CALL(Clipper_Release, self + 0x1a0);
        vt = FIELD(uint32_t, self, 0x20);
        CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 0x5c), self + 0x20);
        if (FIELD(uint8_t, self, 0xc) != 0) {
            uint32_t obj = FIELD(uint32_t, self, 0x8);
            uint32_t arg = FIELD(uint32_t, self, 0x1b4);
            CALL_STD(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)obj, 0), 0x50), obj, arg, 8);
            obj = FIELD(uint32_t, self, 0x8);
            CALL_STD(FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, (uint8_t *)obj, 0), 0x4c), obj);
        }
    }
}
