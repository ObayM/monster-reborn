#include "../decomp.h"

/* state-machine step handling action/selection logic based on low byte of global state */
GAME_FN(0x595780, CDECLCALL, uint32_t, sub_595780, (uint32_t param_1, uint32_t param_2))
{
    uint32_t state = GAME_VAR(uint32_t, 0xa55c8e);
    uint32_t uStack_104 = 0;
    uint32_t uVar2 = 0;
    uint32_t iVar3 = 0;
    uint32_t iVar4 = 0;
    uint32_t uVar6 = 0;
    uint32_t outer = 0;
    uint32_t ret2 = 0;
    uint32_t r = 0;
    uint32_t idx1 = 0;
    uint32_t idx2 = 0;
    uint32_t addr = 0;
    uint16_t val = 0;
    uint8_t *buf = 0;
    uint32_t g = 0;
    uint8_t b = 0;
    uint8_t diff = 0;

    switch (state & 0xff) {
    case 0:
        *(uint16_t *)(param_1 + 4) = (uint16_t)(*(uint16_t *)(param_1 + 4) & 0x1fff);
        iVar3 = CALL_CDECL(0x59dca0, param_1);
        if (iVar3 == 0) {
            return 0;
        }
        if ((((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3) >> (*(uint8_t *)(param_1 + 2) & 1) & 1) == 0) {
            CALL_CDECL(0x5bf800, 0x8b);
        } else {
            iVar3 = CALL_CDECL(0x5b3fa0, param_1, param_2, 0);
            if (iVar3 != 0) {
                GAME_VAR(uint32_t, 0xa55c8e) =
                    (GAME_VAR(uint32_t, 0xa55c8e) & 0xffffff02u) | 2u;
                return 0;
            }
        }
        goto LAB_inc;

    case 1:
        CALL_CDECL(0x5929d0);
        iVar3 = CALL_CDECL(0x5aa440, 0xff00ff);
        uVar2 = GAME_VAR(uint32_t, 0xa55044);
        if (iVar3 == 0) {
            return 0;
        }
        iVar3 = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        iVar4 = CALL_CDECL(0x57b3b0, param_1,
                           ((uint32_t)(uint8_t)GAME_VAR(uint32_t, 0xa55044)) |
                           ((iVar3 & 0xffu) << 8));
        break;

    case 2:
        iVar3 = 0;
        uStack_104 = 0;
        do {
            outer = (uint8_t)uStack_104;
            uVar6 = 0;
            do {
                iVar4 = CALL_CDECL(0x595690, param_1, param_2,
                                   ((uVar6 & 0xffu) << 8) | outer);
                if (iVar4 != 0) {
                    iVar3 = iVar3 + 1;
                }
                uVar6 = uVar6 + 1;
            } while ((int32_t)uVar6 < 5);
            uStack_104 = uStack_104 + 1;
        } while ((int32_t)uStack_104 < 2);

        if (iVar3 == 0) {
            return 1;
        }

        if ((((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3) >> (*(uint8_t *)(param_1 + 2) & 1) & 1) != 0) {
            uStack_104 = CALL_CDECL(0x583440, param_1, 0);
            uStack_104 = uStack_104 & 0xffu;
            ret2 = CALL_CDECL(0x583440, param_1, 0);
            CALL_CDECL(0x56fb40, uStack_104, (uint8_t)(ret2 >> 8));
            iVar3 = 0;
            do {
                uStack_104 = uStack_104 ^ 1u;
                uVar6 = 0;
                do {
                    iVar4 = CALL_CDECL(0x595690, param_1, param_2,
                                       ((uVar6 & 0xffu) << 8) | uStack_104);
                    if (iVar4 != 0) {
                        CALL_CDECL(0x592a90, param_1, uStack_104, uVar6);
                        return 1;
                    }
                    uVar6 = uVar6 + 1;
                } while ((int32_t)uVar6 < 5);
                iVar3 = iVar3 + 1;
            } while (iVar3 < 2);
            return 1;
        }

        r = CALL_CDECL(0x583440, param_1, 0);
        idx1 = (r >> 8) & 0xffu;
        idx2 = r & 1u;
        addr = 0xa55d74u + idx1 * 0x90u + idx2 * 0xd44u;
        val = *(uint16_t *)addr;
        uVar2 = CALL_CDECL(0x402290, (uint32_t)(val & 0xfffu));
        buf = (uint8_t *)guest_frame() + 0x14;
        CALL_CDECL(0x5bdf40, buf, 0x8c, uVar2);
        CALL_CDECL(0x5bf800, buf);
        goto LAB_inc;

    case 3:
        CALL_CDECL(0x5929d0);
        iVar3 = CALL_CDECL(0x5aa440, 0xe000e0);
        uVar2 = GAME_VAR(uint32_t, 0xa55044);
        if (iVar3 == 0) {
            return 0;
        }
        iVar3 = GAME_VAR(uint32_t, 0xa5504c) + GAME_VAR(uint32_t, 0xa55048);
        iVar4 = CALL_CDECL(0x595690, param_1, param_2,
                           ((uint32_t)(uint8_t)GAME_VAR(uint32_t, 0xa55044)) |
                           ((iVar3 & 0xffu) << 8));
        break;

    default:
        return 1;
    }

    if (iVar4 == 0) {
        return 0;
    }
    iVar3 = CALL_CDECL(0x592b00, param_1, uVar2, iVar3);
    if (iVar3 == 0) {
        return 0;
    }

LAB_inc:
    g = GAME_VAR(uint32_t, 0xa55c8e);
    b = (uint8_t)g;
    diff = (uint8_t)((uint8_t)(b + 1) ^ b);
    GAME_VAR(uint32_t, 0xa55c8e) = g ^ (uint32_t)diff;
    return 0;
}
