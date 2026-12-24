#include "../decomp.h"

/* forwards three arguments to 0x487c70 as a thiscall on the global object at 0x5f3404 */
GAME_FN(0x486ce0, CDECLCALL, uint32_t, sub_486ce0, (uint32_t a0, uint32_t a1, uint32_t a2)) {
    return CALL_THIS(0x487c70, GAME_VAR(uint32_t, 0x5f3404), a0, a1, a2);
}
