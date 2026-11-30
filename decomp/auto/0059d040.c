#include "../decomp.h"

/* if item count for id 0x436 is positive, call 0x5b9170 with flags then 0x578460 with count*500 */
GAME_FN(0x59d040, CDECLCALL, void, sub_59d040_59d040, (uint32_t param_1)) {
    int32_t n = (int32_t)CALL_CDECL(0x5699c0, 0x436);
    if (n > 0) {
        uint32_t flags = (param_1 != 0 ? 0x8000u : 0u) | 0x1eu;
        CALL_CDECL(0x5b9170, flags, 0x436, 1, 0);
        CALL_CDECL(0x578460, param_1, (uint32_t)(n * 500));
    }
}
