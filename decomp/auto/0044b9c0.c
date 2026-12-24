#include "../decomp.h"

/* returns the global value at 0x5f3290 */
GAME_FN(0x44b9c0, CDECLCALL, uint32_t, GetGlobal_5f3290_44b9c0, (void)) {
    return GAME_VAR(uint32_t, 0x5f3290);
}
