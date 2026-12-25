#include "../decomp.h"

/* forwards to two helper routines in sequence */
GAME_FN(0x401e20, CDECLCALL, uint32_t, sub_401e20, (void)) {
    CALL(sub_401e30);
    return CALL(sub_401e40);
}
