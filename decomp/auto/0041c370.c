#include "../decomp.h"

/* returns the global value at 0x5f33e0 */
GAME_FN(0x41c370, CDECLCALL, uint32_t, sub_41c370, (void)) {
    return GAME_VAR(uint32_t, 0x5f33e0);
}
