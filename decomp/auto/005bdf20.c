#include "../decomp.h"

/* forwards two arguments to FormatInt_5bdec0 and returns its result */
GAME_FN(0x5bdf20, CDECLCALL, uint32_t, sub_5bdf20, (uint32_t a, uint32_t b)) {
    return CALL(FormatInt_5bdec0, a, b);
}
