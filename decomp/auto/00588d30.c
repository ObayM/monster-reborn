#include "../types/duel.h"

/* Ancient Telescope: look at the cards on top of the other player's deck */
GAME_FN(0x588d30, CDECLCALL, uint32_t, Run_AncientTelescope, (Effect *effect)) {
    if (effect->negated) return 0;
    if (PLAYER_OF(1 - effect->player)->deck_count == 0) return 0;
    uint32_t kind = CALL(Card_Kind, effect->id);
    uint32_t result = CALL(Selection_Open, effect->player, 5, kind & 0xffff, 0);
    return result & 0xffff0000;
}
