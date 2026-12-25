#include "../types/events.h"

/* Grave_ToHand, but the card being shown is credited to the effect's player */
GAME_FN(0x575d50, CDECLCALL, uint32_t, Grave_ToHandBy, (Effect *effect, uint32_t player, Card *card)) {
    if ((int32_t)CALL(Grave_FindCard, player, card) < 0) return 0;

    uint32_t side = player & 1;
    uint32_t secret = effect->player != player;
    uint32_t id = card->id;
    uint32_t hand_count = PLAYER_OF(side)->hand_count;
    uint32_t fusion = CALL(Card_IsFusion, id);
    uint32_t from = side | PLACE_GRAVE << 1 | Card_Serial(card->word) << 8;
    uint32_t to = side | (fusion ? PLACE_FUSION : PLACE_HAND) << 1 | hand_count << 8;
    CALL(Event_Post, EVENT_MOVE_CARD, from, to, secret);

    if (CALL(Card_IsFusion, card->id)) return 1;
    uint32_t by = effect->player;
    hand_count = PLAYER_OF(by)->hand_count;
    uint32_t kind = CALL(Card_Kind, card->id);
    CALL(Event_Post, EVENT_OF(effect->player, EVENT_SHOW_HAND_CARD), kind, hand_count, 0);
    return 1;
}
