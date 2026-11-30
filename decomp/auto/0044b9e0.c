#include "../decomp.h"

/* thin cdecl wrapper that forwards its single argument to 0x44baf0 */
GAME_FN(0x44b9e0, CDECLCALL, uint32_t, sub_44b9e0, (uint32_t a)) {
    return CALL_CDECL(0x44baf0, a);
}
