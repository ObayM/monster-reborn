#include "../types/duel.h"

/* fills the effect with a card in a player's hand, then asks if it can be used from there */
GAME_FN(0x57e220, CDECLCALL, uint32_t, Effect_CanUseInHand, (uint16_t *rec, uint32_t sel, int32_t base)) {
    uint32_t player = sel & 1;
    Card *card = &PLAYER_OF(sel)->hand[base];

    rec[0] = (uint16_t)(card->word & 0xfff);
    /* the place bits become PLACE_HAND, the player bit becomes the hand's owner */
    rec[1] = (uint16_t)(((rec[1] & 0xbfd6) ^ player) | (PLACE_HAND << 1));
    /* the card's serial number goes into the serial bits, the rest stays */
    rec[2] = (uint16_t)(((Card_Serial(card->word) << 5) ^ rec[2]) & 0x1fe0 ^ rec[2]);
    return CALL(Effect_CanUseSet, rec, 0);
}
