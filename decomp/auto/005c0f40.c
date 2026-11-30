#include "../decomp.h"

/* maps an index 0..0x7f to the range -10000..0 (scaled by 10000/127) */
GAME_FN(0x5c0f40, CDECLCALL, int32_t, sub_5c0f40_5c0f40, (int32_t *p)) {
    int32_t v = *p;
    if (v > 0x7f || v < 0) {
        return 0;
    }
    return (v * 10000) / 0x7f - 10000;
}
