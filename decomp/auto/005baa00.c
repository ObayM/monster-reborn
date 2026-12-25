#include "../decomp.h"

GAME_FN(0x5baa00, CDECLCALL, uint32_t, Chain_GetActions, (uint32_t param_1, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t res;

    switch (param_3) {
    case 0:
    case 5:
        res = CALL(Chain_CanUseAt, param_1, GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 1u, param_2, param_3 + param_4);
        if (res != 0)
            return (res & 0xFFFF0000u) | 8u;
        return 0;

    case 0xb:
        res = CALL(Chain_CanUseInHand, param_1, param_2, param_4);
        if (res != 0)
            return (res & 0xFFFF0000u) | 8u;
        return 0;

    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        return CALL(Menu_CanViewPile, param_2, param_3);

    default:
        return param_3 & 0xFFFF0000u;
    }
}
