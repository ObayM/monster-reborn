#include "../decomp.h"

/* Searches a per-player card list for card 0x527 and triggers activation events when found. */
GAME_FN(0x5a5ea0, CDECLCALL, uint32_t, sub_5a5ea0, (uint32_t param_1)) {
    uint8_t *area;
    uint16_t count;
    uint32_t i;

    if (CALL_CDECL(0x5709d0, param_1, 0x527) == 0)
        return 1;

    area = (uint8_t *)&GAME_VAR(uint8_t, 0x00a563ae) + (param_1 & 1) * 0xd44u;
    count = FIELD(uint16_t, area, 0);
    if (count == 0)
        return 1;

    for (i = 0; i < (uint32_t)count; i++) {
        uint16_t cardIdx = FIELD(uint16_t, area, 0x2 + 2 * i);
        uint8_t attr = FIELD(uint8_t, area, 0x42 + 2 * i);

        if ((attr & 0x0f) != 3)
            continue;

        if ((uint16_t)CALL_CDECL(0x4022e0, (uint32_t)cardIdx) != 0x527)
            continue;

        uint8_t b1 = FIELD(uint8_t, area, 0x43 + 2 * i);
        uint32_t loc = CALL_CDECL(0x5687d0, (uint32_t)b1);

        if (((loc >> 8) & 0xff) != 0x0f)
            continue;

        uint32_t low = loc & 0xff;
        uint32_t idx = (loc >> 16) + (low & 1) * 0x6a2u;
        uint8_t *tbl = (uint8_t *)&GAME_VAR(uint8_t, 0x00a569e8);

        if (FIELD(uint8_t, tbl, idx * 2) != 0x40)
            continue;

        uint8_t b2 = FIELD(uint8_t, tbl, idx * 2 + 1);
        uint32_t bit = (uint32_t)(b2 & 1);
        uint32_t high = (uint32_t)(b2 >> 4);
        uint32_t tmp = CALL_CDECL(0x402460, 0x527);

        CALL_CDECL(0x578400, param_1, tmp);
        CALL_CDECL(0x576110, low, 0x0f, (uint32_t)b1, bit, high,
                   ((uint32_t)b2 >> 1) & 1, ((uint32_t)b2 >> 2) & 1);

        if (bit != low) {
            CALL_CDECL(0x5b9170, bit ? 0x800eu : 0x0eu, high, 0, 0);
        }
        CALL_CDECL(0x5b9170, bit ? 0x800eu : 0x0eu, high, 0x11, 0);
        return 0;
    }

    return 1;
}
