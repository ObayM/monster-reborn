#include "../cards.h"

/* takes a card from the graveyard into the other player's hand */
GAME_FN(0x575e80, CDECLCALL, uint32_t, Grave_ToOpponentsHand, (Effect *effect, uint32_t player, Card *picked))
{
    if ((int)CALL(Grave_FindCard, player, picked) < 0) return 0;
    uint32_t secret = effect->player != 1 - player, other = -1 - player & 1,
        count = COUNT(other, 4) & 0xff, moved = picked->word;
    uint32_t place = CALL(Card_IsFusion, moved & 0xfff) ? PLACE_FUSION : PLACE_HAND;
    moved = picked->word;
    send_message(EVENT_MOVE_CARD, (player & 1) | PLACE_GRAVE << 1 | Card_Serial(moved) << 8,
        (place | (count & 0xff) << 7) << 1 | other, secret);
    if (!CALL(Card_IsFusion, FIELD(uint16_t, picked, 0) & 0xfff)) {
        count = COUNT(-1 - effect->player, 4) & 0xff;
        send_message(effect->player ? EVENT_SHOW_HAND_CARD : EVENT_SHOW_HAND_CARD | 0x8000,
            CALL(Card_Kind, FIELD(uint16_t, picked, 0) & 0xfff), count, 0);
    }
    return 1;
}
