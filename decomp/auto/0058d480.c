#include "../decomp.h"

/* handles an incoming command: posts events and updates command/state flags based on its fields */
GAME_FN(0x58d480, CDECLCALL, uint16_t, sub_58d480, (void *p1, void *p2)) {
    if ((FIELD(uint8_t, p1, 4) & 4) != 0)
        return 0;

    if (p2 != (void *)0) {
        uint32_t v;
        uint32_t w;
        uint32_t r;

        v = CALL(Card_Type, (uint32_t)FIELD(uint16_t, p2, 0)) & 0xffffu;
        if (v >= 0x15u && v <= 0x16u) {
            w = FIELD(uint16_t, p2, 2);
            CALL(Event_Post, (w << 15) | 0xb1u, (w >> 1) & 0x1fu, 1u, 0u);
            FIELD(uint8_t, p2, 4) = (uint8_t)(FIELD(uint8_t, p2, 4) | 0x0eu);
            w = FIELD(uint16_t, p2, 2);
            r = CALL(Place_DestroyNegated, (uint32_t)p1, w & 1u, (w >> 1) & 0x1fu);
            return r & 0xffff0000u;
        }
    }

    {
        uint32_t f = (FIELD(uint16_t, p1, 2) >> 6) & 0x3fu;
        if (f >= 0x20u && f <= 0x22u) {
            uint32_t w = FIELD(uint16_t, p1, 0x10);
            uint32_t a = (w >> 8) & 1u;
            uint32_t c = (w >> 9) & 0xfu;
            uint32_t idx = a * 3396u + c * 144u;

            if ((FIELD(uint32_t, (uint8_t *)Place_Card, idx) & 0xfffu) != 0) {
                uint32_t r;
                CALL(Event_Post, ((w & 0xff01u) << 7) | 0xb1u, c, 1u, 0u);
                w = FIELD(uint16_t, p1, 0x10);
                a = (w >> 8) & 1u;
                c = (w >> 9) & 0xfu;
                r = CALL(Place_DestroyNegated, (uint32_t)p1, a, c);
                return r & 0xffff0000u;
            }
        }
    }

    return 0;
}
