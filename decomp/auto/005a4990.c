#include "../decomp.h"

/* scan state counter in 0xa57800; for each slot, try Place_HasActive and on success fire 0x5ba490, advancing the counter */
GAME_FN(0x5a4990, CDECLCALL, uint32_t, sub_5a4990, (int32_t param)) {
    uint32_t v = GAME_VAR(uint32_t, 0xa57800);
    if ((v & 0x7f00) > 0x400) {
        return 1;
    }
    uint32_t side = 1 - (uint32_t)param;
    uint32_t base = (side & 1) * 0xd44;
    for (;;) {
        uint32_t idx = (v >> 8) & 0x7f;
        uint32_t off = idx * 0x90 + base;
        uint32_t lo = GAME_VAR(uint32_t, Place_Card + off) & 0xfff;
        uint32_t r = CALL(Place_HasActive, side, idx, 0x5ef);
        if (r != 0) {
            uint32_t w = GAME_VAR(uint32_t, Place_Card + off);
            uint32_t a = (((idx & 0x1f) | (side << 15) | 0x820) << 16) | (lo & 0xffff);
            uint32_t b = ((w >> 12) & 1) + ((w >> 24) & 0x7f) * 2;
            CALL(sub_5ba490, a, b, 0);
            uint32_t c = GAME_VAR(uint32_t, 0xa57800);
            uint32_t d = (((c & 0xff00) + 0x100) ^ c) & 0x7f00;
            GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)d;
            return 0;
        }
        uint32_t c = GAME_VAR(uint32_t, 0xa57800);
        uint32_t d = (((c & 0xff00) + 0x100) ^ c) & 0x7f00;
        GAME_VAR(uint16_t, 0xa57800) ^= (uint16_t)d;
        v = GAME_VAR(uint32_t, 0xa57800);
        if ((v & 0x7f00) > 0x400) {
            return 1;
        }
    }
}
