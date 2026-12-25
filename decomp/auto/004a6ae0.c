#include "../decomp.h"

/* DirectSound-style init: create the COM object, set cooperative level, create a secondary buffer and set its wave format from the flags at +0xc */
GAME_FN(0x4a6ae0, THISCALL, uint32_t, DirectSound_Init, (uint8_t *self)) {
    uint32_t wfx[5];
    uint32_t desc[5];
    uint32_t obj;
    int32_t flags;
    uint32_t n;

    CALL(DirectSound_Release, self);
    FIELD(uint32_t, self, 0x10) = CALL(WinApp_GetCurrentWindow);
    if (FIELD(uint8_t, self, 0x14) == 0) {
        return 1;
    }
    if (WIN32(CoCreateInstance, 0x5ddb40, 0, 7, 0x5ddb30, self + 4) != 0) {
        return 2;
    }
    obj = FIELD(uint32_t, self, 4);
    if (CALL_STD(((uint32_t *)FIELD(uint32_t, obj, 0))[0x28 / 4], obj, 0) != 0) {
        return 3;
    }
    if (FIELD(int32_t, self, 0xc) != 7) {
        obj = FIELD(uint32_t, self, 4);
        if (CALL_STD(((uint32_t *)FIELD(uint32_t, obj, 0))[0x18 / 4], obj, FIELD(uint32_t, self, 0x10), 2) == 0) {
            uint32_t buf;
            desc[0] = 0x14;
            desc[1] = 1;
            desc[2] = 0;
            desc[3] = 0;
            desc[4] = 0;
            obj = FIELD(uint32_t, self, 4);
            if (CALL_STD(((uint32_t *)FIELD(uint32_t, obj, 0))[0xc / 4], obj, desc, self + 8, 0) == 0) {
                flags = FIELD(int32_t, self, 0xc);
                n = (uint32_t)((flags >> 2) & 3) + 1;
                FIELD(uint16_t, wfx, 0) = 1;
                FIELD(uint16_t, wfx, 2) = (uint16_t)((flags & 1) + 1);
                FIELD(uint32_t, wfx, 4) = n * 11025;
                FIELD(uint32_t, wfx, 8) = n * 11025 * 4;
                FIELD(uint16_t, wfx, 12) = 4;
                FIELD(uint16_t, wfx, 14) = (uint16_t)((((uint32_t)(flags >> 1)) & 1) * 8 + 8);
                FIELD(uint16_t, wfx, 16) = 0;
                buf = FIELD(uint32_t, self, 8);
                CALL_STD(((uint32_t *)FIELD(uint32_t, buf, 0))[0x38 / 4], buf, wfx);
                return 0;
            }
        }
        FIELD(uint32_t, self, 0xc) = 7;
    }
    obj = FIELD(uint32_t, self, 4);
    if (CALL_STD(((uint32_t *)FIELD(uint32_t, obj, 0))[0x18 / 4], obj, FIELD(uint32_t, self, 0x10), 1) == 0) {
        return 0;
    }
    CALL(DirectSound_Release, self);
    return 4;
}
