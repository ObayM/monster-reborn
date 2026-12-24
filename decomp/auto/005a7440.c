#include "../decomp.h"

/* scans a player's 0xd44-byte record for matching cards and posts event 0x8e */
GAME_FN(0x5a7440, CDECLCALL, uint32_t, sub_5a7440, (uint32_t param_1)) {
    uint32_t sel, base, i, eax_state;
    uint8_t *p;

    if (CALL_CDECL(0x5709d0, param_1, 0x3c4) == 0)
        return 1;

    sel = param_1 & 1;
    base = sel * 0xd44;

    if (*(uint16_t *)(0xa563ae + base) == 0)
        return 1;

    eax_state = sel;
    p = (uint8_t *)(0xa563f0 + base);

    for (i = 0; ; ) {
        uint16_t w = *(uint16_t *)p;
        eax_state = (eax_state & 0xffff0000u) | (uint32_t)*(uint16_t *)(p - 0x40);
        if ((w & 0xf) == 3) {
            eax_state = CALL_CDECL(0x4022e0, eax_state);
            if ((eax_state & 0xffff) == 0x3c4 && (w & 0xf0) == 0) {
                uint32_t ch = (uint32_t)(w >> 8);
                uint32_t r2;
                eax_state = CALL_CDECL(0x5687d0, ch);
                r2 = eax_state;
                eax_state = (r2 >> 8) & 0xff;
                if (eax_state == 0xf) {
                    uint32_t r3 = CALL_CDECL(0x402460, 0x3c4);
                    uint32_t r4 = CALL_CDECL(0x578400, param_1, r3);
                    uint32_t p2 = (ch << 8) | ((r2 & 1) | 0x1e);
                    uint32_t p3 = ((uint32_t)*(uint8_t *)(0xa55d68 + base) << 8) | ((param_1 & 1) | 0x16);
                    eax_state = (r4 & 0xffffff00u) | ((param_1 & 1) | 0x16);
                    eax_state = CALL_CDECL(0x5b9170, 0x8e, p2, p3, 0);
                }
            }
        }
        i++;
        p += 2;
        if ((int32_t)i >= (int32_t)*(uint16_t *)(0xa563ae + base))
            break;
    }
    return 1;
}
