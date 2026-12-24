#include "../decomp.h"

/* state-machine handler with side-dependent logic, toggling bit0 of the status word on entry */
GAME_FN(0x5a1240, CDECLCALL, uint32_t, sub_5a1240, (uint32_t param_1)) {
    uint32_t toggle;
    uint32_t state;

    toggle = ((uint32_t)GAME_VAR(uint16_t, 0xa57840) ^ param_1) & 1u;
    state = GAME_VAR(uint32_t, 0xa577fc) & 0xffu;
    GAME_VAR(uint16_t, 0xa57840) ^= (uint16_t)toggle;

    if (state == 0) {
        CALL_CDECL(0x5798f0, 0, 0);
        CALL_CDECL(0x5a0d60, 0xa55d64, param_1, 0, 0);
        {
            uint32_t edx = GAME_VAR(uint32_t, 0xa54e5c) & 1u;
            GAME_VAR(uint16_t, 0xa57840) &= 0xff9bu;
            if (param_1 == edx) {
                CALL_CDECL(0x5bdbd0, param_1, 0, 0);
            }
        }
        {
            uint32_t side = param_1 & 1u;
            uint16_t v = *(uint16_t *)(uintptr_t)(0xa55d6e + 0xd44u * side);
            CALL_CDECL(0x5b9170, 0x56, (uint32_t)v, 0, 0);
        }
        {
            uint32_t edx = GAME_VAR(uint32_t, 0xa577fc);
            uint32_t bl = GAME_VAR(uint8_t, 0xa577fc);
            edx = edx + 1u;
            edx = (edx & 0xffffff00u) | ((edx ^ bl) & 0xffu);
            edx &= 0xffu;
            GAME_VAR(uint16_t, 0xa577fc) ^= (uint16_t)edx;
        }
        return 0;
    }
    if (state == 1) {
        uint32_t t = ((uint32_t)GAME_VAR(uint8_t, 0xa54e5c) >> 1) & 3u;
        t = t >> (param_1 & 31u);
        if (t & 1u) {
            if (CALL_CDECL(0x5b1310, param_1) != 0) {
                uint32_t a = GAME_VAR(uint8_t, 0xa579a6) & 0x70u;
                uint32_t c = GAME_VAR(uint16_t, 0xa57840) & 0xf8e7u;
                GAME_VAR(uint16_t, 0xa57840) = (uint16_t)(c | (a << 4));
                return 1;
            }
            {
                uint32_t v = GAME_VAR(uint8_t, 0xa577fa);
                GAME_VAR(uint16_t, 0xa577fc) &= 0xff00u;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)v;
            }
            return 0;
        }
        {
            uint32_t esi = 0;
            uint32_t edi;
            int check45;
            if (CALL_CDECL(0x5a0cd0) != 0) return 0;
            edi = CALL_CDECL(0x481a10);
            if ((int32_t)edi > 0) {
                if (CALL_CDECL(0x5709d0, param_1, 0x246) != 0) {
                    esi = 2;
                    check45 = 0;
                } else {
                    check45 = 1;
                }
            } else {
                check45 = 1;
            }
            if (check45) {
                if (edi == 4) {
                    CALL_CDECL(0x44ef40, 1);
                    {
                        uint32_t e = GAME_VAR(uint32_t, 0xa577fc) & 0xff0au;
                        GAME_VAR(uint16_t, 0xa558b4) = 0;
                        e |= 0xau;
                        GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)e;
                    }
                    return 0;
                }
                if (edi == 5) {
                    CALL_CDECL(0x44ef40, 1);
                    {
                        uint32_t e = GAME_VAR(uint32_t, 0xa577fc) & 0xff0au;
                        GAME_VAR(uint16_t, 0xa558b4) = 1;
                        e |= 0xau;
                        GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)e;
                    }
                    return 0;
                }
            }
            if (GAME_VAR(uint32_t, 0xa54e54) & 0x102u) {
                esi = CALL_CDECL(0x5709d0, param_1, 0x246) + 1u;
            }
            if (esi == 0) return 0;
            CALL_CDECL(0x5bf800, 0xddu - (esi == 2 ? 1u : 0u));
            CALL_CDECL(0x5bf9a0, 3, 2);
            {
                uint32_t e = GAME_VAR(uint32_t, 0xa577fc) & 0xff0au;
                e |= 0xau;
                GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)e;
            }
            return 0;
        }
    }
    if (state == 10) {
        if (GAME_VAR(uint16_t, 0xa558b4) == 2) {
            uint16_t w = GAME_VAR(uint16_t, 0xa577fc);
            GAME_VAR(uint16_t, 0xa577fc) = (uint16_t)((w & 0xff01u) | 1u);
            return 0;
        }
        {
            uint32_t r = CALL_CDECL(0x5709d0, param_1, 0x246);
            uint32_t diff = (uint32_t)GAME_VAR(uint16_t, 0xa558b4) - r;
            if (diff == 0xffffffffu) {
                uint32_t v = GAME_VAR(uint8_t, 0xa577fa);
                GAME_VAR(uint16_t, 0xa577fc) &= 0xff00u;
                GAME_VAR(uint16_t, 0xa57800) &= 0x7fffu;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)v;
                return 0;
            }
            if (diff == 0u) {
                uint32_t v = GAME_VAR(uint8_t, 0xa577fa);
                GAME_VAR(uint16_t, 0xa577fc) &= 0xff00u;
                GAME_VAR(uint16_t, 0xa57800) &= 0x7fffu;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)v;
                CALL_CDECL(0x5797c0, param_1, 0x246, 1);
                return 0;
            }
            if (diff == 1u) {
                uint32_t v = GAME_VAR(uint8_t, 0xa577fa);
                GAME_VAR(uint16_t, 0xa577fc) &= 0xff00u;
                GAME_VAR(uint16_t, 0xa57800) |= 0x8000u;
                v &= 0xffu;
                v |= 0x0c00u;
                GAME_VAR(uint16_t, 0xa577fa) = (uint16_t)v;
                return 0;
            }
            return 0;
        }
    }
    GAME_VAR(uint16_t, 0xa57840) &= 0xff67u;
    {
        uint32_t v = ((uint32_t)GAME_VAR(uint16_t, 0xa57840) >> 8) & 7u;
        CALL_CDECL(0x413af0, v);
    }
    return 1;
}
