#include "../decomp.h"

/* polls a device-like object (vtbl 0x1c = acquire, 0x24 = get data) and fills a double-buffered 0x100-byte state block */
GAME_FN(0x4a6860, THISCALL, uint32_t, DirectKeyboard_Poll, (uint8_t *self)) {
    uint32_t *obj;
    uint32_t r;
    uint32_t *p;
    int i;

    if (FIELD(uint32_t, self, 0x20c) == 0)
        return 1;
    FIELD(uint32_t, self, 4) = 1 - FIELD(uint32_t, self, 4);
    for (;;) {
        obj = (uint32_t *)FIELD(uint32_t, self, 0x20c);
        if (FIELD(uint8_t, self, 0x210) == 0) {
            r = CALL_STD(((uint32_t *)*obj)[0x1c / 4], obj);
            if (r != 0)
                break;
            FIELD(uint8_t, self, 0x210) = 1;
            continue;
        }
        r = CALL_STD(((uint32_t *)*obj)[0x24 / 4], obj, 0x100,
                     self + (FIELD(uint32_t, self, 4) << 8) + 8);
        if (r != 0x8007001e) {
            if (r == 0)
                return 0;
            p = (uint32_t *)(self + (FIELD(uint32_t, self, 4) << 8) + 8);
            for (i = 0x40; i != 0; i--)
                *p++ = 0;
            FIELD(uint8_t, self, 0x210) = 0;
            return 1;
        }
        obj = (uint32_t *)FIELD(uint32_t, self, 0x20c);
        r = CALL_STD(((uint32_t *)*obj)[0x1c / 4], obj);
        if (r != 0)
            break;
    }
    FIELD(uint8_t, self, 0x210) = 0;
    p = (uint32_t *)(self + (FIELD(uint32_t, self, 4) << 8) + 8);
    for (i = 0x40; i != 0; i--)
        *p++ = 0;
    return 1;
}
