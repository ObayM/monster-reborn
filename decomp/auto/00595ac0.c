#include "../decomp.h"

/* step one state machine phase for an entity and update its selection/save data */
GAME_FN(0x595ac0, CDECLCALL, uint32_t, sub_595ac0, (uint16_t *param_1)) {
    uint16_t state = GAME_VAR(uint16_t, 0xa55c8e);
    uint32_t uVar4 = ((((uint8_t *)param_1)[2] & 1u) ^ (uint32_t)(state >> 8));
    uint32_t phase = (uint32_t)(state & 0xffu);
    uint32_t tmp;

    switch (phase) {
    case 0:
        param_1[2] = (uint16_t)(param_1[2] & 0x1fff);
        GAME_VAR(uint16_t, 0xa55c8e) = (uint16_t)(GAME_VAR(uint16_t, 0xa55c8e) & 0xff);
        break;

    case 1:
        if (CALL_CDECL(0x56a000, uVar4) != 0 &&
            CALL_CDECL(0x570b40, uVar4) != 0) {
            tmp = CALL_CDECL(0x4022e0,
                             (uint32_t)*param_1,
                             (uint32_t)(((uint16_t)param_1[2] & 0x1fe0) >> 5));
            if (CALL_CDECL(0x599e30, uVar4, tmp) != 0) {
                CALL_CDECL(0x5bcfc0,
                           uVar4,
                           (uint32_t)*param_1,
                           (uint32_t)(((uint16_t)param_1[2] & 0x1fe0) >> 5));
                GAME_VAR(uint8_t, 0xa55c8e) =
                    (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1u);
                return 0;
            }
        }
        GAME_VAR(uint32_t, 0xa57824) =
            GAME_VAR(uint32_t, 0xa57824) & 0xffff0000u;
        GAME_VAR(uint16_t, 0xa57822) = 0;
        GAME_VAR(uint8_t, 0xa55c8e) =
            (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 2u);
        return 0;

    case 2: {
        uint32_t flag = (uVar4 != 0) ? 0x8000u : 0u;
        uint32_t g22 = GAME_VAR(uint16_t, 0xa57822);
        uint32_t g24 = GAME_VAR(uint32_t, 0xa57824);

        tmp = CALL_CDECL(0x4022e0,
                         g22 & 0xfffu,
                         ((g22 & 0x1000u) >> 0xc) +
                             ((((g24 & 0xffffu) >> 8) & 0x7fu) * 2u),
                         0);
        CALL_CDECL(0x5b9170, flag | 0xdfu, tmp);
        CALL_CDECL(0x5b9170, flag | 8u, uVar4, 0xeu, 0);
        break;
    }

    case 3: {
        uint32_t oldword, byteB, tmp4, tmp3, delta;

        param_1[uVar4 * 2u + 3u] = GAME_VAR(uint16_t, 0xa57822);
        param_1[uVar4 * 2u + 4u] = GAME_VAR(uint16_t, 0xa57824);
        param_1[2] = (uint16_t)((param_1[2] & 0x1fff) | 0x8000);

        oldword = GAME_VAR(uint16_t, 0xa55c8e);
        tmp4 = (oldword & 0xff00u) + 0x100u;
        byteB = (uint32_t)GAME_VAR(uint8_t, 0xa55c8e);
        tmp3 = tmp4 ^ byteB;

        if ((tmp3 & 0xff00u) < 0x200u) {
            GAME_VAR(uint16_t, 0xa55c8e) =
                (uint16_t)((((tmp4 >> 8) & 0xffu) << 8) | 1u);
            return 0;
        }

        delta = ((byteB + 1u) ^ byteB) & 0xffu;
        GAME_VAR(uint16_t, 0xa55c8e) =
            (uint16_t)((uint16_t)tmp3 ^ (uint16_t)delta);
        return 0;
    }

    default:
        return 1;
    }

    GAME_VAR(uint8_t, 0xa55c8e) =
        (uint8_t)(GAME_VAR(uint8_t, 0xa55c8e) + 1u);
    return 0;
}
