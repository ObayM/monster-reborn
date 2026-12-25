#include "../types/events.h"

/* posts an event: card words among the arguments get their kind worked out, then it goes on the list and into the replay */
GAME_FN(0x5b9170, CDECLCALL, void, Event_Post, (uint32_t number, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint16_t rec[4];
    uint16_t event_number, event_arg1, event_arg2, event_arg3;
    uint32_t card, kind, seed;

    /* a running replay doesn't record new events */
    if ((GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x180) == 0x80)
        return;

    event_number = (uint16_t)number;
    event_arg1 = (uint16_t)arg1;
    event_arg2 = (uint16_t)arg2;
    event_arg3 = (uint16_t)arg3;

    switch (number & 0xfff) {
    case EVENT_SHUFFLE_DECK:
        seed = CALL(Rand_Next);
        event_arg1 = (uint16_t)seed;
        event_arg2 = (uint16_t)(seed >> 16);
        break;
    /* the first argument is a card word: replace its id with the kind of card */
    case EVENT_DECK_TO_HAND: case EVENT_REMOVE_FROM_DECK: case EVENT_DECK_TO_PLACE: case EVENT_DECK_TO_GRAVE:
    case EVENT_DECK_TO_BANISHED: case EVENT_ADD_ON_DECK: case EVENT_ADD_UNDER_DECK:
    case EVENT_ADD_TO_GRAVE: case EVENT_ADD_TO_BANISHED:
    case EVENT_REMOVE_FROM_HAND: case EVENT_ADD_TO_HAND:
    case EVENT_GRAVE_TO_HAND: case EVENT_REMOVE_FROM_GRAVE: case EVENT_GRAVE_TO_BANISHED:
    case EVENT_PUT_IN_GRAVE: case EVENT_REMOVE_FROM_FUSION: case EVENT_FUSION_TO_GRAVE:
    case EVENT_BANISHED_TO_GRAVE:
        card = ((arg2 & 0xffff) << 16) | (arg1 & 0xffff);
        kind = CALL(Card_Kind, card & 0xfff);
        card = (kind & 0xfff) | (card & 0xfffff000);
        event_arg1 = (uint16_t)card;
        event_arg2 = (uint16_t)(card >> 16);
        break;
    /* the same, with the card word in the second argument */
    case EVENT_SPECIAL_SUMMON_CARD: case EVENT_PUT_MONSTER: case EVENT_PUT_SPECIAL_SUMMON: case EVENT_SET_CARD:
    case 0xaa:
        card = ((arg3 & 0xffff) << 16) | (arg2 & 0xffff);
        kind = CALL(Card_Kind, card & 0xfff);
        card = (kind & 0xfff) | (card & 0xfffff000);
        event_arg2 = (uint16_t)card;
        event_arg3 = (uint16_t)(card >> 16);
        break;
    }

    if (Event_Count < 0x100) {
        GAME_VAR(uint16_t, ADDR(Event_List) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_number;
        GAME_VAR(uint16_t, ADDR(Event_ListArg1) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg1;
        GAME_VAR(uint16_t, ADDR(Event_ListArg2) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg2;
        GAME_VAR(uint16_t, ADDR(Event_ListArg3) + (GAME_VAR(uint32_t, ADDR(Event_Count)) & 0xffff) * 8) = event_arg3;
        Event_Count = Event_Count + 1;
    }

    rec[3] = event_arg3;
    rec[2] = event_arg2;
    rec[0] = event_number;
    rec[1] = event_arg1;
    CALL(Replay_AddEvent, rec);
}
