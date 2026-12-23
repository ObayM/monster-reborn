#include "../decomp.h"

/* forwards two arguments plus a zero to a thiscall method on the object in global 0x5f3404 */
GAME_FN(0x486cc0, CDECLCALL, uint32_t, sub_486cc0, (uint32_t a, uint32_t b)) {
    return CALL_THIS(0x487b00, GAME_VAR(uint32_t, 0x5f3404), a, b, 0);
}
