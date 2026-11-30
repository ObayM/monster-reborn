#include "../decomp.h"

/* Processes the two sides' slots flagged by a mask, calling per-slot handlers and updating the pending-mask global */
GAME_FN(0x576960, CDECLCALL, uint32_t, sub_576960_576960, (uint16_t *p1, uint32_t p2, int32_t p3, uint32_t p4)) {
    uint32_t old = GAME_VAR(uint32_t, 0xa577f0);
    uint32_t bit = (p4 >> 1) & 1;
    uint32_t mask = CALL_CDECL(0x576300, p1, p2, bit);
    uint32_t side, slot;
    int32_t sh;

    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t s = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ side;
        sh = (int32_t)(s << 4);
        for (slot = 0; (int32_t)slot <= 10; slot++, sh++) {
            if (mask & (1u << (sh & 31))) {
                CALL_CDECL(0x576360, s, slot, bit, (uint32_t)*p1);
            }
        }
    }

    if (GAME_VAR(uint32_t, 0xa577f0) != 0) {
        CALL_CDECL(0x598d70);
        if (CALL_CDECL(0x5699c0, 0x453) != 0) {
            p4 |= 0x10000;
        }
        CALL_CDECL(0x579810);
        GAME_VAR(uint32_t, 0xa577f0) = mask | old;
        for (side = 0; (int32_t)side < 2; side++) {
            uint32_t s = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ side;
            int32_t off = 0;
            sh = (int32_t)(s << 4);
            slot = 0;
            for (;;) {
                uint32_t b = 1u << (sh & 31);
                if (mask & b) {
                    uint32_t w = (uint32_t)*(uint16_t *)(0xa55d74 + off + (s & 1) * 0xd44) & 0xfff;
                    int32_t r = (int32_t)CALL_CDECL(0x567ad0, w);
                    int32_t t = p3;
                    uint32_t v;
                    if (r != 0 && (p3 == 0xb || p3 == 0xd)) {
                        t = 0xc;
                    }
                    GAME_VAR(uint32_t, 0xa577f0) = GAME_VAR(uint32_t, 0xa577f0) & ~b;
                    v = p1[1];
                    CALL_CDECL(0x576b30, s, slot, t,
                               (uint32_t)((((v >> 14) & 1) ^ (v & 1)) != s) + p4,
                               (uint32_t)*p1);
                }
                slot++;
                off += 0x90;
                sh++;
                if (off > 0x5a0) break;
            }
        }
        CALL_CDECL(0x579890);
    }
    return GAME_VAR(uint32_t, 0xa577f0) ^ old;
}
