#include "../decomp.h"

/* runs two initialization routines in sequence and returns the second one's result */
GAME_FN(0x401ea0, CDECLCALL, uint32_t, sub_401ea0, (void)) {
    CALL_CDECL(0x401eb0);
    return CALL_CDECL(0x401ec0);
}
