#include "../decomp.h"

/* thin thunk: forwards its single argument to atoi_5c4345 and passes its result through */
GAME_FN(0x5c43d0, CDECLCALL, uint32_t, sub_5c43d0, (uint32_t param_1)) {
    return CALL(atoi_5c4345, param_1);
}
