#include "../decomp.h"

/* thunk: forwards to FUN_005c5aba with a mode/flag argument of 0x40 */
GAME_FN(0x5c5aeb, CDECLCALL, uint32_t, Crt_FOpen, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Crt_FOpenShared, param_1, param_2, 0x40);
}
