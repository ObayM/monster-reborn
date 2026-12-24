#include "../decomp.h"

/* forwards to two helper routines in sequence */
GAME_FN(0x401e20, CDECLCALL, uint32_t, sub_401e20, (void)) {
    CALL_CDECL(0x401e30);
    return CALL_CDECL(0x401e40);
}
