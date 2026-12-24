#include "../decomp.h"

/* Phase step handler keyed on the global phase byte at 0xa55c8a; returns the next phase (16-bit) or 0 */
GAME_FN(0x58a2c0, CDECLCALL, uint16_t, sub_58a2c0, (uint8_t *param)) {
    if ((FIELD(uint8_t, param, 4) & 4) != 0)
        return 0;
    switch (GAME_VAR(uint8_t, 0xa55c8a)) {
    case 0x7d:
        CALL_CDECL(0x5796c0, (uint32_t)(FIELD(uint8_t, param, 2) & 1),
                   (uint32_t)GAME_VAR(uint16_t, 0xa57822), 0);
        break;
    case 0x7e:
        if (GAME_VAR(uint16_t, 0xa558b4) != 0) {
            CALL_CDECL(0x5bcee0, (uint32_t)(FIELD(uint8_t, param, 2) & 1),
                       (uint32_t)FIELD(uint16_t, param, 0));
            return 0x7d;
        }
        break;
    case 0x7f:
        if (((const uint8_t *)0xa55d68)[(FIELD(uint8_t, param, 2) & 1) * 0xd44] != 0 &&
            (int32_t)CALL_CDECL(0x56a400, (uint32_t)(FIELD(uint8_t, param, 2) & 1)) != -1) {
            uint32_t block = FIELD(uint8_t, param, 2) & 1;
            if (((const uint8_t *)0xa55d68)[block * 0xd44] != 0) {
                int32_t i = 0;
                uint32_t v = block;
                for (;;) {
                    v = ((const uint32_t *)0xa56434)[i + v * 0x351];
                    int32_t r = (int32_t)CALL_CDECL(0x402690, v & 0xfff);
                    if (r == 0) {
                        r = (int32_t)CALL_CDECL(0x5685c0, v & 0xfff);
                        if (r == 0)
                            break;
                    }
                    i = i + 1;
                    v = FIELD(uint8_t, param, 2) & 1;
                    if ((int32_t)(uint32_t)((const uint8_t *)0xa55d68)[v * 0xd44] <= i)
                        return 0;
                }
                if ((((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3) >>
                     (FIELD(uint8_t, param, 2) & 1) & 1) == 0) {
                    CALL_CDECL(0x5bf800, 0x2d);
                    CALL_CDECL(0x5bf9a0, 1, 0);
                    return 0x7e;
                }
                GAME_VAR(uint16_t, 0xa558b4) = 0;
                return 0x7e;
            }
        }
        break;
    case 0x80: {
        uint32_t slot = (uint32_t)param;
        if ((int32_t)CALL_CDECL(0x583470, (uint32_t)param, 0, (uint32_t)&slot) != 0) {
            CALL_CDECL(0x577880, (uint32_t)param, slot & 0xff, (slot >> 8) & 0xff);
        }
        return 0x7f;
    }
    }
    return 0;
}
