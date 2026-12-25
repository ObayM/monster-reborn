#include "../types/duel.h"

/* the deck must still hold enough cards to draw for every card given up */
GAME_FN(0x5820a0, CDECLCALL, uint32_t, CanUse_CardDestruction, (Effect *effect, uint32_t unused, uint32_t value)) {
    uint32_t player = effect->player;
    uint32_t hand = PLAYER_OF(player)->hand_count;
    uint32_t deck = PLAYER_OF(player)->deck_count;
    return (int32_t)deck >= (int32_t)(hand - value);
}
