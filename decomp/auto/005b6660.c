#include "../decomp.h"

/* checks param against the entries of a small table at 0x5dd850; returns 1 on first match, else 0 */
GAME_FN(0x5b6660, CDECLCALL, uint32_t, sub_5b6660_5b6660, (uint32_t param_1)) {
    int32_t p = 0x5dd850;
    do {
        if (CALL_CDECL(0x5b5e00, param_1, (uint32_t)p) != 0) {
            return 1;
        }
        p += 8;
    } while (p < 0x5dd858);
    return 0;
}
