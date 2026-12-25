#include "../types/duel.h"

/* whether the player has a card that could still go on the chain: on the table always, in the hand only on their turn */
GAME_FN(0x57ef90, CDECLCALL, uint32_t, Player_HasChainable, (Effect *cause, uint32_t player)) {
    Effect effect = {0};
    CALL(MemCopy, &effect, cause, sizeof(Effect));
    effect.player = player & 1;

    Player *self = PLAYER_OF(player);

    /* the monster and spell places */
    for (uint32_t place = 0; place < PLACE_FIELD; place++) {
        Place *spot = &self->places[place];
        if (spot->card.id == 0) continue;
        effect.place = place;
        effect.id = spot->card.id;
        effect.serial = Card_Serial(spot->card.word);
        uint32_t can;
        if (spot->face_up) can = CALL(Effect_CanUseFaceUp, &effect, cause);
        else can = CALL(Effect_CanUseSet, &effect, cause);
        if (can) return 1;
    }

    /* from the hand only on the player's own turn */
    if (player != (Duel_Phase & 1)) return 0;

    for (uint32_t i = 0; i < self->hand_count; i++) {
        effect.place = PLACE_HAND;
        effect.id = self->hand[i].id;
        effect.serial = Card_Serial(self->hand[i].word);
        if (CALL(Effect_CanUseSet, &effect, cause)) return 1;
    }
    return 0;
}
