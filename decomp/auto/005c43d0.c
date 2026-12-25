#include "../decomp.h"

/* thin thunk: forwards its single argument to Atoi_Parse and passes its result through */
GAME_FN(0x5c43d0, CDECLCALL, uint32_t, Atoi_Wrapper, (uint32_t param_1)) {
    return CALL(Atoi_Parse, param_1);
}
