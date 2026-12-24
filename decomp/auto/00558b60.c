#include "../decomp.h"

/* clears some state and then tail-calls another routine, returning its result */
GAME_FN(0x558b60, CDECLCALL, uint32_t, sub_558b60, (void)) {
    CALL_CDECL(0x558b70);
    return CALL_CDECL(0x558b80);
}
