#include "../decomp.h"

/* calls two cdecl helpers; the second is a tail call whose result is returned */
GAME_FN(0x540dd0, CDECLCALL, uint32_t, sub_540dd0, (void)) {
    CALL_CDECL(0x540de0);
    return CALL_CDECL(0x540df0);
}
