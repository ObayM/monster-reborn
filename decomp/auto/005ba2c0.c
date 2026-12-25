#include "../decomp.h"

/* returns true when the function at List_AnyPredicateTrue_41f570 reports zero */
GAME_FN(0x5ba2c0, CDECLCALL, uint32_t, sub_5ba2c0, (void)) {
    uint32_t r = CALL(List_AnyPredicateTrue_41f570);
    return (r == 0) ? 1 : 0;
}
