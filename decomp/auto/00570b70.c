#include "../decomp.h"

/* 0 only if param_2 passes the first test but not the second one together with param_1's */
GAME_FN(0x570b70, CDECLCALL, uint32_t, sub_570b70, (uint32_t param_1, uint32_t param_2)) {
    if (CALL(sub_567a00, param_2) == 0) return 1;
    return CALL(Card_IsSpecial_5675f0, param_2) != 0 && CALL(sub_569cb0, param_1) != 0;
}
