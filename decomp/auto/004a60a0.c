#include "../decomp.h"

/* returns a lazily-initialized global, initializing it once when it is still -1 */
GAME_FN(0x4a60a0, CDECLCALL, int32_t, sub_4a60a0, (void)) {
    if (GAME_VAR(int32_t, 0x5eca08) == -1) {
        CALL(Display_CachePixelDepth);
    }
    return GAME_VAR(int32_t, 0x5eca08);
}
