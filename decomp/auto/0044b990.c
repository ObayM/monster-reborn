#include "../decomp.h"

/* returns whether the game mode global is 5 or 7 */
GAME_FN(0x44b990, CDECLCALL, uint32_t, Duel_IsMode5Or7, (void)) {
    uint32_t v = Duel_Mode;
    if (v == 5 || v == 7) {
        return 1;
    }
    return 0;
}
