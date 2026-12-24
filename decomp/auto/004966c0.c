#include "../decomp.h"

/* clears global state, then tail-calls the next routine */
GAME_FN(0x4966c0, CDECLCALL, uint32_t, sub_4966c0, (void)) {
    CALL_CDECL(0x4966d0);
    return CALL_CDECL(0x4966e0);
}
