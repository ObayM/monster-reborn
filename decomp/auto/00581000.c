#include "../types/duel.h"

GAME_FN(0x581000, CDECLCALL, uint32_t, CanUse_IfOpponentHasHand, (const Effect *effect)) {
    uint32_t player = effect->player;
    return PLAYERS[player ^ 1].hand_count != 0;
}
