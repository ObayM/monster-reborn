#include "../decomp.h"

/* Assigns sequential indices (bits 6..13) to the entries of two vectors, stored 0x460 bytes apart */
GAME_FN(0x41e360, THISCALL, void, CardViews_RenumberHands, (uint32_t *self)) {
    uint32_t *p = self + 1;
    int n = 2;
    do {
        int count;
        uint32_t i;
        if (p[0] == 0) {
            count = 0;
        } else {
            count = ((int32_t)(p[1] - p[0])) >> 4;
        }
        i = 0;
        if (count > 0) {
            uint32_t off = 0;
            do {
                uint32_t idx = i & 0xff;
                uint32_t obj = FIELD(uint32_t, (uint8_t *)p[0] + off, 4);
                off += 0x10;
                i++;
                FIELD(uint16_t, obj, 0x24) = (uint16_t)((idx << 6) | (FIELD(uint16_t, obj, 0x24) & 0xc03f));
            } while ((int32_t)i < count);
        }
        p += 0x118;
        n--;
    } while (n != 0);
}
