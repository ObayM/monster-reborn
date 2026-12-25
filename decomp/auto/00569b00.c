#include "../decomp.h"

/* sums the results of the Card_CountMatching helper called with flag 1 and flag 0 for the same argument */
GAME_FN(0x569b00, CDECLCALL, int32_t, sub_569b00, (uint32_t arg)) {
    int32_t a = (int32_t)CALL(Card_CountMatching, 1, arg, 0xffffffff);
    int32_t b = (int32_t)CALL(Card_CountMatching, 0, arg, 0xffffffff);
    return b + a;
}
