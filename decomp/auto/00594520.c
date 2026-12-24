#include "../decomp.h"

static void state_inc_594520(void)
{
    uint32_t old = GAME_VAR(uint32_t, 0xa55c8e);
    uint8_t lo = (uint8_t)old;
    uint8_t delta = (uint8_t)((uint8_t)(lo + 1u) ^ lo);
    GAME_VAR(uint32_t, 0xa55c8e) = old ^ (uint32_t)delta;
}

static void state_dec_594520(void)
{
    uint32_t old = GAME_VAR(uint32_t, 0xa55c8e);
    uint8_t lo = (uint8_t)old;
    uint8_t delta = (uint8_t)((uint8_t)(lo - 1u) ^ lo);
    GAME_VAR(uint32_t, 0xa55c8e) = old ^ (uint32_t)delta;
}

/* switch-dispatched state handler operating on a per-object context */
GAME_FN(0x594520, CDECLCALL, uint32_t, sub_594520, (uint8_t *param_1))
{
    uint32_t state = GAME_VAR(uint32_t, 0xa55c8e) & 0xffu;

    switch (state) {
    case 0: {
        int32_t iVar3;
        uint32_t bVar1 = 0;

        FIELD(uint16_t, param_1, 4) =
            (uint16_t)(FIELD(uint16_t, param_1, 4) & 0x1fffu);

        iVar3 = (int32_t)CALL_CDECL(0x59dca0, param_1);

        if ((FIELD(uint16_t, param_1, 2) & 0x0fc0u) == 0x0480u) {
            uint8_t bVar6 = FIELD(uint8_t, param_1, 0x10);
            uint32_t uVar5 = (uint32_t)FIELD(uint8_t, param_1, 0x11);
            uint32_t idx1 = (uint32_t)(bVar6 & 1u) * 0x351u + uVar5 * 0x24u;
            uint32_t v1 = GAME_VAR(uint32_t, (0xa55d74u + idx1 * 4u));

            if ((v1 & 0xfffu) != 0) {
                uint32_t addr2 = 0xa55d7au + uVar5 * 0x90u
                                 + (uint32_t)(bVar6 & 1u) * 0xd44u;
                uint8_t v2 = GAME_VAR(uint8_t, addr2);

                if ((v2 & 1u) == 0) {
                    if (CALL_CDECL(0x56c510, (uint32_t)bVar6, uVar5) != 0) {
                        if (((uint32_t)FIELD(uint16_t, param_1, 2) & 1u)
                            != (uint32_t)bVar6) {
                            bVar1 = 1;
                        }
                    }
                }
            }
        }

        if (iVar3 < 1) {
            if (bVar1 != 0) {
                GAME_VAR(uint32_t, 0xa558b4) = 0;
            }
        } else if (bVar1 != 0) {
            uint32_t shiftCount =
                (uint32_t)FIELD(uint16_t, param_1, 2) & 1u;
            uint32_t sel =
                (GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u;
            sel = (sel >> (shiftCount & 31u)) & 1u;

            if (sel == 0) {
                CALL_CDECL(0x5bf800, 0x103u);
                CALL_CDECL(0x5bf9a0, 3u, 0xffffffffu);
            } else {
                GAME_VAR(uint32_t, 0xa558b4) = 2;
            }
        } else {
            GAME_VAR(uint32_t, 0xa558b4) = 1;
        }
        break;
    }

    case 1:
        FIELD(uint16_t, param_1, 10) =
            (uint16_t)(GAME_VAR(uint32_t, 0xa558b4) + 1u);
        if (GAME_VAR(uint32_t, 0xa558b4) == 0) {
            return 1;
        }
        break;

    case 2: {
        uint32_t bit =
            (uint32_t)FIELD(uint16_t, param_1, 2) & 1u;
        uint32_t sel =
            ((GAME_VAR(uint32_t, 0xa54e5c) >> 1) & 3u) >> (bit & 31u);

        if ((sel & 1u) != 0) {
            uint32_t uVar2 =
                CALL_CDECL(0x5b0150, param_1, bit, 0xffffffffu, 1u);
            uint32_t bitAfter =
                (uint32_t)FIELD(uint8_t, param_1, 2) & 1u;
            CALL_CDECL(0x592a90, param_1, bitAfter, uVar2);
            return 1;
        }
        CALL_CDECL(0x5bf800, 0x79u);
        break;
    }

    case 3: {
        uint32_t iVar3;
        uint32_t uVar2;

        if ((GAME_VAR(uint32_t, 0xa54e54) & 0x102u) != 0) {
            state_dec_594520();
            return 0;
        }

        CALL_CDECL(0x5929d0);
        iVar3 = CALL_CDECL(0x5aa440, 0xe0u);
        uVar2 = GAME_VAR(uint32_t, 0xa55044);

        if (iVar3 != 0) {
            uint32_t iVar4;
            iVar3 = GAME_VAR(uint32_t, 0xa5504c)
                    + GAME_VAR(uint32_t, 0xa55048);
            iVar4 = CALL_CDECL(0x59dc50, param_1,
                               GAME_VAR(uint32_t, 0xa55044), iVar3);
            if (iVar4 != 0) {
                uint32_t r = CALL_CDECL(0x592b00, param_1, uVar2, iVar3);
                if (r != 0) {
                    state_inc_594520();
                    return 1;
                }
            }
        }
        return 0;
    }

    default:
        return 0;
    }

    state_inc_594520();
    return 0;
}
