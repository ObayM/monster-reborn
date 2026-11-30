#include "../decomp.h"

/* thunk: calls the routine at 0x44c710 as thiscall on the global object at 0x5f6d98 */
GAME_FN(0x542840, CDECLCALL, uint32_t, sub_542840, (void)) {
    return CALL_THIS(0x44c710, (void *)0x5f6d98);
}
