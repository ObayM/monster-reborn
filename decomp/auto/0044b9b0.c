#include "../decomp.h"

/* returns true when the global game state at Duel_Mode equals 6 */
GAME_FN(0x44b9b0, CDECLCALL, int32_t, Duel_IsMode6, (void)) {
    return GAME_VAR(int32_t, ADDR(Duel_Mode)) == 6;
}
