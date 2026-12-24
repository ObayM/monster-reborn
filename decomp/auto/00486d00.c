#include "../decomp.h"

/* thin cdecl wrapper that forwards three args to the thiscall target with global this at 0x5f3404 */
GAME_FN(0x486d00, CDECLCALL, uint32_t, sub_486d00, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL_THIS(0x487df0, GAME_VAR(uint32_t, 0x5f3404), a, b, c);
}
