#include "../types/duel.h"

/* Spiritualism targets a card in one of the spell and trap zones */
GAME_FN(0x57c250, CDECLCALL, uint32_t, Target_Spiritualism, (Effect *effect, uint32_t target)) {
    uint32_t player = target & 0xff;
    uint32_t place = (target >> 8) & 0xff;

    if (place < 5) return 0;

    Place *spot = PLACE_OF(player, place);
    if (spot->card.id == 0) return 0;
    return effect->player != player;
}
