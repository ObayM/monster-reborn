#include "../decomp.h"

/* for each player slot in both sides, if effect 0xa5 check passes, run the 0x578390/0x5787f0 follow-up (skipping the caller's own slot) */
GAME_FN(0x59cb10, CDECLCALL, void, sub_59cb10, (uint32_t side, int32_t idx)) {
    int32_t pass;
    for (pass = 0; pass < 2; pass++) {
        uint32_t s = side;
        int32_t i = 0;
        int32_t off = 0;
        if (pass != 0) {
            s = 1 - side;
        }
        do {
            if ((s != side || i != idx) &&
                CALL_CDECL(0x569790, s, i, 0xa5) != 0) {
                uint32_t v = GAME_VAR(uint16_t, 0xa55d74 + (s & 1) * 0xd44 + off) & 0xfff;
                CALL_CDECL(0x578390, s, v, i);
                CALL_CDECL(0x5787f0, s, 500);
            }
            off += 0x90;
            i++;
        } while (off < 0x2d0);
    }
}
