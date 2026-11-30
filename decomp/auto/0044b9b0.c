#include "../decomp.h"

/* returns true when the global game state at 0x5f3294 equals 6 */
GAME_FN(0x44b9b0, CDECLCALL, int32_t, State_Is6_44b9b0, (void)) {
    return GAME_VAR(int32_t, 0x5f3294) == 6;
}
