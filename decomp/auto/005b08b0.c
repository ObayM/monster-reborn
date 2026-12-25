#include "../decomp.h"

/* runs four setup/update stages on the same argument, returning the result of the third */
GAME_FN(0x5b08b0, CDECLCALL, uint32_t, sub_5b08b0, (uint32_t arg)) {
    uint32_t r;
    CALL(sub_5b08e0, arg);
    CALL(sub_5b09c0, arg);
    r = CALL(sub_5b0a50, arg);
    CALL(sub_5b0950, arg);
    return r;
}
