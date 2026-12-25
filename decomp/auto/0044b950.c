#include "../types/duel.h"

/* True in the game modes 0, 1 and 3. */
GAME_FN(0x44b950, CDECLCALL, uint32_t, Duel_KeepsResult, (void)) {
    return Duel_Mode == MODE_DUEL || Duel_Mode == MODE_MATCH || Duel_Mode == MODE_NETWORK;
}
