#include "../types/duel.h"

/* brings the card a graveyard-retrieval effect picked back to a hand */
GAME_FN(0x584270, CDECLCALL, uint16_t, Run_GraveToHand, (Effect *effect)) {
    if (effect->negated || effect->target_count != 2)
        return 0;

    uint32_t player = effect->player;
    uint32_t card_word = effect->targets[0] | (uint32_t)effect->targets[1] << 16;
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 8);
    *slot = card_word;

    uint32_t found = CALL(Grave_FindCopy, player, Card_Serial(card_word));
    if ((int32_t)found < 0)
        return found & 0xffff0000u;

    return CALL(Grave_ToHandBy, effect, effect->player, slot) & 0xffff0000u;
}
