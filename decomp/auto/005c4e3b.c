#include "../decomp.h"

/* itoa-style wrapper: (value, buffer, radix) -> calls the worker with an is-signed-negative flag, returns buffer */
GAME_FN(0x5c4e3b, CDECLCALL, uint32_t, Crt_IntToString, (int32_t value, uint32_t buf, int32_t radix)) {
    uint32_t neg = 0;
    if (radix == 10 && value < 0) {
        neg = 1;
    }
    CALL(Crt_UintToString, value, buf, radix, neg);
    return buf;
}
