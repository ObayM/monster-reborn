#include "../types/duel.h"

/* true in the modes that keep the duel's result on screen: a duel, a match or a network game */
GAME_FN(0x44b950, CDECLCALL, uint32_t, Duel_KeepsResult, (void)) {
    return Duel_Mode == MODE_DUEL || Duel_Mode == MODE_MATCH || Duel_Mode == MODE_NETWORK;
}
