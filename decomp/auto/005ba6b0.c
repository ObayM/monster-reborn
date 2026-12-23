#include "../decomp.h"

/* builds a 20-byte key block from two parameters, probes the game's config table and forwards a packed value */
GAME_FN(0x5ba6b0, CDECLCALL, uint32_t, sub_5ba6b0,
        (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4))
{
    uint16_t buf[10]; /* 20-byte key block at stack offsets 0x10..0x23 */
    uint32_t edx, eax;
    uint32_t cfg;
    int k;

    for (k = 0; k < 10; k++) buf[k] = 0;

    edx = (param_1 >> 24) & 1;
    edx <<= 2;
    edx |= (param_1 >> 21) & 3;
    edx <<= 11;
    edx |= (param_1 >> 16) & 0x1f;
    edx <<= 1;
    eax = (param_1 >> 31) & 1;
    eax &= 0x8fc1;
    edx |= eax;

    buf[0] = (uint16_t)param_1;
    buf[1] = (uint16_t)edx;
    buf[2] = (uint16_t)((param_2 & 0xff) << 5);

    cfg = GAME_VAR(uint32_t, 0xa55c94);
    if ((cfg & 0x7f00) == 0) {
        if (CALL_CDECL(0x59dd90, &buf[0], param_3, param_4) == 0)
            return 0;
        {
            uint32_t x = buf[1];
            uint32_t c = (x & 0x3e) | (x << 16);
            c = (c << 5) | (x & 0x4000);
            c = (c << 1) | (x & 0x3000);
            c = (c << 9) | (uint32_t)buf[0];
            return CALL_CDECL(0x5ba310, 1, c, param_2, 0);
        }
    } else {
        uint32_t i = 0;
        for (;;) {
            uint8_t  b = ((uint8_t *)&GAME_VAR(uint8_t, 0xa55c96))[i];
            uint32_t t = ((uint32_t *)&GAME_VAR(uint32_t, 0xa55ca8))[i];
            buf[1] = (uint16_t)((buf[1] & 0xf03f) | (((uint32_t)b & 0x3f) << 6));
            buf[8] = (uint16_t)t;
            buf[9] = (uint16_t)(t >> 16);
            if (CALL_CDECL(0x59dd90, &buf[0], param_3, param_4) != 0) {
                uint32_t found = ((uint32_t *)&GAME_VAR(uint32_t, 0xa55ca8))[i];
                uint32_t x = buf[1];
                uint32_t c = (x & 0xfc0) | (x << 12);
                c = (c << 4) | (x & 0x3e);
                c = (c << 5) | (x & 0x4000);
                c = (c << 1) | (x & 0x3000);
                c = (c << 9) | (uint32_t)buf[0];
                return CALL_CDECL(0x5ba310, 1, c, param_2, found);
            }
            i++;
            {
                uint32_t lim = (GAME_VAR(uint32_t, 0xa55c94) >> 8) & 0x7f;
                if ((int32_t)i >= (int32_t)lim)
                    return 0;
            }
        }
    }
}
