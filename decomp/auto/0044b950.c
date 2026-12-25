#include "../decomp.h"

/* returns 1 if global Duel_Mode is 0, 1, or 3, else 0 */
GAME_FN(0x44b950, CDECLCALL, uint32_t, sub_44b950, (void)) {
    uint32_t val = GAME_VAR(uint32_t, Duel_Mode);
    if (val == 0 || val == 1 || val == 3) {
        return 1;
    }
    return 0;
}
