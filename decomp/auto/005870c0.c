#include "../decomp.h"

/* checks an object's flags/state and either applies its action to the tables or posts an event */
GAME_FN(0x5870c0, CDECLCALL, uint16_t, sub_5870c0, (uint8_t *p))
{
    uint16_t w;
    uint8_t g;
    uint32_t sel, i, off, sum;

    if (FIELD(uint8_t, p, 4) & 4)
        return 0;

    w = FIELD(uint16_t, p, 2);
    g = GAME_VAR(uint8_t, 0xa577fa);

    if ((((uint8_t)w ^ g) & 1) == 0 && (g & 0xe) == 2) {
        sel = (uint8_t)w & 1;
        sum = 0;
        off = 0;
        for (i = 0; i < 5; i++) {
            uint8_t *slot = (uint8_t *)(0xa55d74u + sel * 0xd44u + off);
            if ((FIELD(uint32_t, slot, 0) & 0xfffu) != 0)
                sum += CALL_CDECL(0x56f690, sel, i);
            off += 0x90;
        }
        CALL_CDECL(0x576940, (uint32_t)p, 0x1fu << (sel << 4));
        {
            uint32_t v = CALL_CDECL(0x5be050, sum);
            CALL_CDECL(0x5784e0, 1u - sel, v);
        }
        return 0;
    }

    CALL_CDECL(0x5b9170,
               ((uint32_t)w << 15) | 0x94u,
               (((uint32_t)(uint8_t)w) >> 1) & 0x1fu,
               0u, 0u);
    return 0;
}
