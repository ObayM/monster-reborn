#include "../decomp.h"

/* forwards two arguments plus a zero flag to the worker at 0x578860 */
GAME_FN(0x578b60, CDECLCALL, uint32_t, sub_578b60, (uint32_t param_1, uint32_t param_2)) {
    return CALL_CDECL(0x578860, param_1, param_2, 0);
}
