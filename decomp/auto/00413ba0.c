#include "../decomp.h"

/* cdecl wrapper: forwards its 4 args to a thiscall method on the object pointed to by global 0x5f2fc4 */
GAME_FN(0x413ba0, CDECLCALL, uint32_t, sub_413ba0, (uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    return CALL_THIS(0x4140b0, GAME_VAR(uint32_t, 0x5f2fc4), a, b, c, d);
}
