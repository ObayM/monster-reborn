#include "../types/duel.h"

/* Carries out a card leaving the table: it waits for the tribute marks, shows them, then moves the card
 * to its owner's graveyard or off the table, and lets the animation show the move. */
GAME_FN(0x4074f0, CDECLCALL, void, Command_MoveAcrossField, (void)) {
    uint32_t state = Command_State;
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t to_banished = Event_Arg2 & 0xffffu;
    uint32_t step = state & 0x7fu;

    if (step > 3u) {
        Command_State = state & 0xffffbfffu;
        return;
    }

    if (step == 0 || step == 2) {
        /* wait until every mark on the table has finished showing */
        uint32_t marks = (uint32_t)PlaceMarks_Instance;
        uint32_t current = *(uint32_t *)(uintptr_t)(marks + 8);
        uint32_t last = *(uint32_t *)(uintptr_t)(marks + 0xc);
        uint32_t resume = state;

        if (current != last) {
            do {
                uint32_t object = *(uint32_t *)(uintptr_t)(current + 4);
                uint32_t show = *(uint32_t *)(uintptr_t)(*(uint32_t *)(uintptr_t)object + 4);
                if ((CALL_THIS(show, object) & 0xffu) != 0)
                    return;
                last = *(uint32_t *)(uintptr_t)(marks + 0xc);
                current += 0x10;
            } while (current != last);
            resume = Command_State;
        }

        resume = resume ^ (((resume + 1) ^ resume) & 0x7fu);
        Command_State = resume;
        return;
    }

    if (step == 1) {
        uint32_t flags_byte = *(uint8_t *)(uintptr_t)(ADDR(Place_Flags) + place * 0x90u + (player & 1u) * 0xd44u);
        uint32_t tribute_spot = (((flags_byte << 8) | (place & 0xffu)) << 6) | (player & 1u);
        (void)tribute_spot;

        CALL(PlaceMarks_ShowTribute, player, place);

        uint32_t resume = Command_State;
        resume = (resume ^ (((resume + 1) ^ resume) & 0x7fu)) & 0xffffc07fu;
        Command_State = resume;
        return;
    }

    Card *table_card = (Card *)(uintptr_t)CALL(Card_At, player, place, 0);
    uint32_t stripped = table_card->word & 0xff1fffffu;
    table_card->word = stripped;

    /* a monster that leaves to the graveyard wakes Last Will, unless it is one of the tokens */
    if (player == (stripped >> 12 & 1u) && (int32_t)place < 5 && to_banished == 0) {
        uint32_t kind = CALL(Card_Kind, stripped & 0xfffu) & 0xffffu;
        if (kind < 0x780u || (CALL(Card_Kind, table_card->word & 0xfffu) & 0xffffu) > 0x783u)
            PLACE_OF(player, PLACE_ITSELF)->state |= 1u << PLAYER_FLAG_LOST_MONSTER;
    }

    CALL(Card_Copy, &Moving_Card, table_card);

    uint32_t owner = player & 1u;
    uint16_t place_flags = *(uint16_t *)(uintptr_t)(ADDR(Place_Flags) + place * 0x90u + owner * 0xd44u);
    uint32_t from_spot = (((((uint32_t)place_flags << 13) & 0xffffu) | (place & 0x1fu)) << 1) | owner;

    /* the card goes to its owner's graveyard, or is banished; the high half of the destination spot
     * comes from the caller's frame and is handed on untouched */
    uint32_t moving = Moving_Card;
    uint32_t to_stack = ORIG_STACK(uint32_t, 0x0c);
    uint32_t to_spot = (((moving >> 12) ^ (to_stack & 0xffu)) & 1u) ^ to_stack;
    to_spot &= 0xc041u;
    to_spot |= (to_banished != 0) ? 0x5eu : 0x5cu;
    to_spot = (to_stack & 0xffff0000u) | (to_spot & 0xffffu);

    uint32_t from_low = from_spot & 0xffffu;
    CALL(Card_TakeAway, from_low & 1u, (from_low >> 1) & 0x1fu, (from_low >> 6) & 0xffu);

    uint32_t to_low = to_spot & 0xffffu;
    uint32_t to_index = (to_banished != 0) ? 0u : ((to_spot >> 6) & 0xffu);
    CALL(Card_PutAt, to_low & 1u, (to_low >> 1) & 0x1fu, to_index, &Moving_Card);

    uint32_t in_defense = CALL(Card_IsInDefense, to_low & 1u, (to_low >> 1) & 0x1fu, (to_low >> 6) & 0xffu);
    to_spot = (to_spot & 0xffff0000u) | ((to_spot & 0xbfffu) | ((in_defense & 1u) << 14));

    to_low = to_spot & 0xffffu;
    uint32_t face_up = CALL(Card_IsFaceUp, to_low & 1u, (to_low >> 1) & 0x1fu, (to_low >> 6) & 0xffu);
    to_spot = (to_spot & 0xffff0000u) | ((to_spot & 0x7fffu) | ((face_up & 1u) << 15));

    uint32_t from_stack = ORIG_STACK(uint32_t, 0x14);
    uint32_t from_slot = (from_stack & 0xffff0000u) | from_low;

    CALL(CardAnim_MoveToPlace, Moving_Card & 0xfffu, &from_slot, &to_spot);

    uint32_t resume = Command_State;
    resume = resume ^ (((resume + 1) ^ resume) & 0x7fu);
    Command_State = resume;
}
