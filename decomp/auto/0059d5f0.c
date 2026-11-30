#include "../decomp.h"

/* scans slots 5..9 of both sides for card id 0x519 and triggers its effect when the flag bits allow */
GAME_FN(0x59d5f0, CDECLCALL, uint32_t, sub_59d5f0_59d5f0, (void)) {
    uint32_t result = 0;
    uint32_t side;
    for (side = 0; (int32_t)side < 2; side++) {
        uint32_t who = (GAME_VAR(uint8_t, 0xa577fa) & 1) ^ side;
        uint32_t i;
        uint8_t *p = (uint8_t *)0xa560d0 + (who & 1) * 0x351 * 4;
        for (i = 5; (int32_t)i < 10; i++) {
            uint32_t card = FIELD(uint32_t, p, -0x8c) & 0xfff;
            uint16_t id = (uint16_t)CALL_CDECL(0x4022e0, card);
            if (id == 0x519 && FIELD(uint16_t, p, -0x84) != 0) {
                uint32_t arg = (who != 0 ? 0x8000u : 0u) | 0x88u;
                CALL_CDECL(0x5b9170, arg, i, 0, 0);
                {
                    uint32_t v = FIELD(uint32_t, p, 0);
                    uint32_t b = FIELD(uint8_t, p, -0x86);
                    if (((b >> 1) & ~(v >> 5) & ~(v >> 1) & 1) != 0) {
                        CALL_CDECL(0x578390, who, card, i);
                        CALL_CDECL(0x5787f0, who, 500);
                        result = 1;
                    }
                }
            }
            p += 0x90;
        }
    }
    return result;
}
