#include "../decomp.h"

/* runs two initialization routines in sequence and returns the second one's result */
GAME_FN(0x401ea0, CDECLCALL, uint32_t, sub_401ea0, (void)) {
    CALL(sub_401eb0);
    return CALL(sub_401ec0);
}
