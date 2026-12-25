#include "../decomp.h"

/* thunk: forwards two arguments to FUN_0056a960 with a fixed global context pointer */
GAME_FN(0x56aa50, CDECLCALL, uint32_t, sub_56aa50, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Field_CountMatching, 0xa55d64, param_1, param_2);
}
