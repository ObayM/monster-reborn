#include "../decomp.h"

/* Handles a mode-dependent scripted action, walking per-group slot lists for matching entries. */
GAME_FN(0x58cfd0, CDECLCALL, uint32_t, sub_58cfd0, (uint8_t *param_1)) {
    uint32_t uVar7 = CALL_CDECL(0x583440, param_1, 0u) & 0xffu;
    uint32_t uVar4 = (uint32_t)*(const uint16_t *)(param_1 + 8);

    if ((param_1[4] & 4u) != 0) {
        return 0;
    }

    uint32_t mode = GAME_VAR(uint8_t, 0xa55c8a);
    uint32_t sel = mode - 0x7du;
    if (sel > 3u) {
        return 0;
    }

    switch (sel) {
    case 0: {
        uint32_t r = CALL_CDECL(0x567ad0, uVar4);
        if (r == 0) {
            uint32_t t = (uVar7 != 0) ? 0x8000u : 0u;
            CALL_CDECL(0x5b9170, (t & 0xffffff00u) | 0xf1u, 10u, 0u, 0u);
            CALL_CDECL(0x5b9170, t | 0x60u, 0u, 0u, 0u);
        }
        return 0x78u;
    }
    case 1: {
        uint32_t group = uVar7 & 1u;
        int32_t n = (int32_t)((*(const uint16_t *)(0xa55d68u + group * 0xd44u)) >> 8) - 1;
        if (n >= 0) {
            uint8_t *p = (uint8_t *)(0xa56574u + group * 0xd44u + (uint32_t)n * 4u);
            do {
                uint16_t v = *(const uint16_t *)p;
                if (CALL_CDECL(0x5674e0, (uint32_t)(v & 0xfffu), uVar4) != 0) {
                    CALL_CDECL(0x579660, uVar7, (uint32_t)n,
                               (uint32_t)(uVar7 != (uint32_t)(param_1[2] & 1u)));
                }
                n--;
                p -= 4;
            } while (n >= 0);
        }

        n = (int32_t)((*(const uint16_t *)(0xa55d6au + group * 0xd44u)) >> 8) - 1;
        if (n >= 0) {
            uint8_t *p = (uint8_t *)(0xa566b4u + group * 0xd44u + (uint32_t)n * 4u);
            do {
                uint16_t v = *(const uint16_t *)p;
                if (CALL_CDECL(0x5674e0, (uint32_t)(v & 0xfffu), uVar4) != 0) {
                    CALL_CDECL(0x579690, uVar7, (uint32_t)n,
                               (uint32_t)(uVar7 != (uint32_t)(param_1[2] & 1u)));
                }
                n--;
                p -= 4;
            } while (n >= 0);
        }
        return 0x7du;
    }
    default: {
        uint32_t group = uVar7 & 1u;
        int32_t n = (int32_t)*(const uint8_t *)(0xa55d68u + group * 0xd44u) - 1;
        if (n >= 0) {
            uint8_t *p = (uint8_t *)(0xa56434u + group * 0xd44u + (uint32_t)n * 4u);
            do {
                uint16_t v = *(const uint16_t *)p;
                if (CALL_CDECL(0x5674e0, (uint32_t)(v & 0xfffu), uVar4) != 0) {
                    uint32_t uVar3 = CALL_CDECL(0x5700f0, uVar7, 0xbu, (uint32_t)n,
                                                (uint32_t)(uVar7 != (uint32_t)(param_1[2] & 1u)));
                    CALL_CDECL(0x579310, uVar7, (uint32_t)n, uVar3);
                }
                n--;
                p -= 4;
            } while (n >= 0);
        }
        return 0x7eu;
    }
    }
}
