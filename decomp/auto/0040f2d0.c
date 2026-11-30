#include "../decomp.h"

/* returns the global value at 0x5eb600 */
GAME_FN(0x40f2d0, CDECLCALL, uint32_t, sub_40f2d0, (void)) {
    return GAME_VAR(uint32_t, 0x5eb600);
}
