#include "../decomp.h"

/* calls two initialization routines in sequence, returning the result of the second */
GAME_FN(0x4954d0, CDECLCALL, uint32_t, sub_4954d0, (void)) {
    CALL_CDECL(0x4954e0);
    return CALL_CDECL(0x4954f0);
}
