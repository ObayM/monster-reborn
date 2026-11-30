#include "../decomp.h"

/* returns whether the game mode global is 5 or 7 */
GAME_FN(0x44b990, CDECLCALL, uint32_t, GameMode_Is5Or7_44b990, (void)) {
    uint32_t v = GAME_VAR(uint32_t, 0x5f3294);
    if (v == 5 || v == 7) {
        return 1;
    }
    return 0;
}
