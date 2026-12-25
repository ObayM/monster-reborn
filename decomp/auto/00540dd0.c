#include "../decomp.h"

/* calls two cdecl helpers; the second is a tail call whose result is returned */
GAME_FN(0x540dd0, CDECLCALL, uint32_t, sub_540dd0, (void)) {
    CALL(sub_540de0);
    return CALL(sub_540df0);
}
