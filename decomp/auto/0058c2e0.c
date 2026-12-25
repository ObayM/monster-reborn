#include "../types/events.h"

/* The lasting effect of Inspection: shows a random card of the other player's hand */
GAME_FN(0x58c2e0, CDECLCALL, uint32_t, Run_Inspection, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint32_t from = effect->from;
    uint32_t player = from & 1;
    if (GAME_VAR(Card, ADDR(Place_Card) + (from >> 1 & 0x1f) * 0x90 + player * 0xd44).id != effect->id)
        return 0;
    if ((from & 0x3000) != 0x1000)
        return 0;

    uint32_t other = 1 - player;
    uint32_t count = GAME_VAR(uint16_t, ADDR(Player_HandCount) + other * 0xd44) & 0xff;
    if (count == 0)
        return 0;

    uint32_t index = CALL(Rand_Range, count);
    uint32_t card = CALL(Card_IdAt, other, PLACE_HAND, index) & 0xffff;

    uint32_t posted = CALL(Event_Post, EVENT_OF(other, EVENT_SHOW_RANDOM_PICK), 0, 0, 0);
    CALL(Event_Post, ((posted & 0xffff0000u) | from) << 15 | EVENT_LOOK_AT_CARD, other, (index & 0xff) << 8 | PLACE_HAND, 0);
    CALL(Event_ShowFlip, other, card);
    uint32_t kind = CALL(Card_Kind, card, index, 0);

    return CALL(Event_Post, EVENT_OF(other, EVENT_SHOW_HAND_CARD), kind, index, 0) & 0xffff0000u;
}
