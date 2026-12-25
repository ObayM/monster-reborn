#include "../types/events.h"

/* Destiny Board: lays down its next letter. A letter taken from the hand that Graverobber had stolen costs 2000 */
GAME_FN(0x590d80, CDECLCALL, uint32_t, Run_DestinyBoard, (Effect *effect)) {
    uint16_t from = effect->from;
    uint32_t player = from & 1;
    uint32_t place = (from >> 1) & 0x1f;

    uint32_t zone = CALL(Field_FindFreeSpellZone, player);
    Place *board = PLACE_OF(player, place);
    uint32_t letters = board->turns;

    if (effect->negated)
        return 0;
    if (board->card.id != effect->id)
        return 0;

    if ((from & 0x3000) == 0)   /* part 0 */
        return CALL(Event_Post, (uint32_t)from << 15 | EVENT_SHOW_DESTINY_LETTER, 0, place, 0) & 0xffff0000;
    if (letters > 3)
        return 0;

    uint32_t wanted = KIND_SPIRIT_MESSAGE_I + letters;

    if (CALL(Deck_CountKind, player, wanted) != 0) {
        CALL(Event_Post, EVENT_OF(player, EVENT_COUNT_TURNS), place, 1, 0);
        CALL(Deck_SummonKind, player, wanted, zone);
        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_LETTER), letters + 1, zone, 0);
        return CALL(Event_Post, EVENT_OF(player, EVENT_SHUFFLE_DECK), 0, 0, 0) & 0xffff0000;
    }

    uint8_t hand_count = PLAYER_OF(player)->hand_count;
    if (hand_count == 0)
        return 0;

    uint32_t i = 0;
    for (;;) {
        uint32_t kind = CALL(Card_Kind, PLAYER_OF(player)->hand[i].id);
        if ((kind & 0xffff) == wanted)
            break;
        i++;
        if (hand_count <= i)
            return kind & 0xffff0000;
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_COUNT_TURNS), place, 1, 0);
    uint32_t serial = Card_Serial(PLAYER_OF(player)->hand[i].word);
    CALL(Event_PutOnField, player, PLACE_HAND, serial, player, zone, 1, 0);
    CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_DESTINY_LETTER), letters + 1, zone, 0);

    if (CALL(Player_FindStolenCard, player, Card_Serial(PLAYER_OF(player)->hand[i].word)) == 0)
        return 0;
    uint32_t graverobber = CALL(Card_FromKind, KIND_GRAVEROBBER);
    CALL(Event_ShowCard, player, graverobber);
    return CALL(Player_TakeDamage, player, 2000) & 0xffff0000;
}
