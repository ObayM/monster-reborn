#include "../decomp.h"

/* returns true when the global state at 0x5f3294 equals 3 */
GAME_FN(0x44b980, CDECLCALL, uint32_t, sub_44b980, (void)) {
    return GAME_VAR(uint32_t, 0x5f3294) == 3;
}
