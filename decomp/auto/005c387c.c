#include "../decomp.h"

/* returns 0 if callee's result is nonzero, -1 if it is zero */
GAME_FN(0x5c387c, CDECLCALL, int, sub_5c387c, (uint32_t param_1)) {
    uint32_t r = CALL_CDECL(0x5c37fe, param_1);
    return (r != 0) ? 0 : -1;
}
