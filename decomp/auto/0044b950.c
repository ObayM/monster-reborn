#include "../decomp.h"

/* True in the game modes 0, 1 and 3. */
GAME_FN(0x44b950, CDECLCALL, uint32_t, Duel_KeepsResult, (void)) {
    uint32_t val = Duel_Mode;
    if (val == 0 || val == 1 || val == 3) {
        return 1;
    }
    return 0;
}
