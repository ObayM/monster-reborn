#include "../decomp.h"

/* sets this = *(void**)0x5f33f0 and tail-forwards to the thiscall method at 0x481a20 */
GAME_FN(0x481a10, CDECLCALL, uint32_t, sub_481a10, (void)) {
    return CALL_THIS(0x481a20, GAME_VAR(uint32_t, 0x5f33f0));
}
