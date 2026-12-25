#include "../decomp.h"

/* scans slots 5..9 of both players for card id 0x595 and fires two effect calls; returns 1 if any fired */
GAME_FN(0x59d8f0, CDECLCALL, uint32_t, sub_59d8f0, (void)) {
    uint32_t result = 0;
    uint32_t i = 0;
    do {
        uint32_t ebp = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ i;
        uint32_t slot = ebp & 1;
        uint32_t *p = (uint32_t *)(SpellPlace_State + slot * 0x351 * 4);
        uint32_t n = 5;
        do {
            uint32_t raw = FIELD(uint32_t, p, -0x8c);
            uint32_t id = raw & 0xfff;
            uint16_t r = (uint16_t)CALL(Card_Kind, id);
            if (r == 0x595 && FIELD(uint16_t, p, -0x84) != 0) {
                uint32_t a0 = ((ebp != 0) ? 0x8000u : 0u) | 0x88u;
                CALL(Event_Post_5b9170, a0, n, 0, 0);
                uint32_t v = FIELD(uint32_t, p, 0);
                uint32_t b = FIELD(uint8_t, p, -0x86);
                if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                    uint32_t raw2 = FIELD(uint32_t, p, -0x8c);
                    uint32_t arg2 = ((raw2 >> 12) & 1) + ((raw2 >> 24) & 0x7f) * 2;
                    uint32_t arg1 = (((n & 0x1f) | (ebp << 15) | 0xa20) << 16) | (id & 0xffff);
                    CALL(sub_5ba490, arg1, arg2, 0);
                    result = 1;
                }
            }
            n++;
            p = (uint32_t *)((uint8_t *)p + 0x90);
        } while ((int32_t)n < 10);
        i++;
    } while ((int32_t)i < 2);
    return result;
}
