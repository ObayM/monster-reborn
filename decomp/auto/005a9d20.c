#include "../decomp.h"

/* shifts the 2-bit field from 0xa54e5c and tests bit 0 of the low word */
static uint32_t BitTest_5a9d20(uint32_t p) {
    uint32_t v = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3;
    uint32_t ax = (v >> (p & 31)) & 0xffff;
    return ax & 1;
}

GAME_FN(0x5a9d20, CDECLCALL, uint32_t, sub_5a9d20, (uint32_t param_1, uint32_t param_2)) {
    uint32_t old = GAME_VAR(uint32_t, 0xa57810);
    uint32_t state = (old & 0xffff) >> 9;

    if (state == 0) {
        uint32_t d = old;
        if (!BitTest_5a9d20(param_1)) {
            uint32_t id = CALL_CDECL(0x4022e0, param_2) & 0xffff;
            if (id == 0x435) {
                CALL_CDECL(0x5bf800, 0x1f);
            } else if (id == 0x446) {
                CALL_CDECL(0x5bf800, 0x2e);
            }
            d = GAME_VAR(uint32_t, 0xa57810);
        }
        {
            uint32_t w = d & 0xffff;
            uint32_t nw = ((w & 0xfe00) + 0x200) ^ (w & 0x1ff);
            GAME_VAR(uint16_t, 0xa57822) = 0;
            GAME_VAR(uint16_t, 0xa57810) = (uint16_t)nw;
        }
        return 0;
    }
    if (state != 1) return 1;

    {
        uint16_t sel;
        if (BitTest_5a9d20(param_1)) {
            uint32_t a = param_1 & 1;
            uint8_t b = *(uint8_t *)(0xa55d68 + 0xd44 * a);
            sel = (uint16_t)CALL_CDECL(0x5bddb0, (uint32_t)b);
        } else {
            CALL_CDECL(0x5929d0);
            if (GAME_VAR(uint32_t, 0xa54e54) & 0x102) {
                uint32_t o = GAME_VAR(uint32_t, 0xa57810);
                uint32_t e = (o & 0xfe00) - 1;
                uint32_t c = (~o) & 0x1ff;
                GAME_VAR(uint16_t, 0xa57810) = (uint16_t)(c ^ e);
                return 0;
            }
            if (CALL_CDECL(0x5aa440, 1) == 0) return 0;
            sel = GAME_VAR(uint16_t, 0xa5504c);
        }

        GAME_VAR(uint16_t, 0xa57822) = sel;
        {
            uint32_t idx = 0x351 * (param_1 & 1) + (uint32_t)sel;
            uint32_t edi = (*(uint32_t *)(0xa56434 + idx * 4)) & 0xfff;
            uint32_t id = CALL_CDECL(0x4022e0, param_2) & 0xffff;
            if (id == 0x435) {
            } else if (id == 0x446) {
                if (CALL_CDECL(0x402690, edi) != 0) return 0;
                if (CALL_CDECL(0x5685c0, edi) != 0) return 0;
            } else if (id == 0x47d) {
                if (CALL_CDECL(0x402690, edi) == 0) return 0;
                if ((uint16_t)CALL_CDECL(0x4026c0, edi) >= 5) return 0;
                if (CALL_CDECL(0x567a00, edi) != 0) return 0;
            } else {
                return 0;
            }
        }

        if (!BitTest_5a9d20(param_1)) {
            if (CALL_CDECL(0x5aa480) == 0) return 0;
        }

        {
            uint32_t p3 = ((uint32_t)GAME_VAR(uint8_t, 0xa57822) << 8) | 0xb;
            uint32_t p1 = (param_1 != 0) ? 0x8008 : 8;
            CALL_CDECL(0x5b9170, p1, param_1, p3, 0);
        }
        return 1;
    }
}
