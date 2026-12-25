#include "../cards.h"
#include "../types/std.h"

/* one mark still being shown on the table: a 16-byte entry holding an animation object */
typedef struct MarkEntry {
    uint32_t unknown;               /* 0x00 */
    void *object;                   /* 0x04  virtual slot 4 shows it, and answers 0 once it is done */
    uint32_t rest[2];               /* 0x08 */
} MarkEntry;

/* the list of those marks, an array that may still grow while it is walked through */
typedef struct MarkList {
    uint32_t unknown[2];            /* 0x00 */
    MarkEntry *first;               /* 0x08 */
    MarkEntry *last;                /* 0x0c */
} MarkList;

/* Carries out a card leaving the table: it waits for the tribute marks, shows them, then moves the card
 * to its owner's graveyard or off the table, and lets the animation show the move. */
GAME_FN(0x4074f0, CDECLCALL, void, Command_MoveAcrossField, (void)) {
    uint32_t player = EVENTS.current.player;
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t to_banished = Event_Arg2 & 0xffffu;
    uint32_t step = STATE & 0x7fu;

    if (step > 3u) {
        END_COMMAND();
        return;
    }

    if (step == 0 || step == 2) {
        /* wait until every mark on the table has finished showing */
        MarkList *marks = (MarkList *)PlaceMarks_Instance;
        for (MarkEntry *entry = marks->first; entry != marks->last; entry++) {
            if (VCALL(entry->object, 0x04) & 0xffu)
                return;
        }
        NEXT_STEP();
        return;
    }

    if (step == 1) {
        CALL(PlaceMarks_ShowTribute, player, place);
        NEXT_STEP();
        STATE &= 0xffffc07fu;
        return;
    }

    Card *table_card = (Card *)CALL(Card_At, player, place, 0);
    table_card->word &= 0xff1fffffu;

    /* a monster that leaves to the graveyard wakes Last Will, unless it is one of the tokens */
    if (player == table_card->owner && place < 5 && to_banished == 0) {
        if (KIND(table_card->id) < KIND_INSECT_MONSTER_TOKEN
            || KIND(table_card->id) > KIND_SLIME_TOKEN)
            PLACE_OF(player, PLACE_ITSELF)->state |= 1u << PLAYER_FLAG_LOST_MONSTER;
    }

    CALL(Card_Copy, &Moving_Card, table_card);

    /* where the card lies, as the animations take it */
    Place *from_place = PLACE_OF(player, place);
    uint32_t from_spot = ((((uint32_t)from_place->flags << 13) & 0xffffu) | (place & 0x1fu)) << 1 | player;
    uint32_t from_player = from_spot & 1u;
    uint32_t from_zone = (from_spot >> 1) & 0x1fu;
    uint32_t from_index = (from_spot >> 6) & 0xffu;

    /* where it goes: its owner's graveyard, or off the table; the high half of the destination spot
     * comes from the caller's frame and is handed on untouched */
    uint32_t moving = Moving_Card;
    uint32_t to_stack = ORIG_STACK(uint32_t, 0x0c);
    uint32_t to_spot = (((moving >> 12) ^ (to_stack & 0xffu)) & 1u) ^ to_stack;
    to_spot &= 0xc041u;
    to_spot |= (to_banished ? PLACE_BANISHED : PLACE_GRAVE) << 1 | 0x40u;
    to_spot = (to_stack & 0xffff0000u) | (to_spot & 0xffffu);

    CALL(Card_TakeAway, from_player, from_zone, from_index);

    uint32_t to_player = to_spot & 1u;
    uint32_t to_zone = (to_spot >> 1) & 0x1fu;
    uint32_t to_index = to_banished ? 0u : (to_spot >> 6) & 0xffu;
    CALL(Card_PutAt, to_player, to_zone, to_index, &Moving_Card);

    uint32_t in_defense = CALL(Card_IsInDefense, to_player, to_zone, (to_spot >> 6) & 0xffu);
    to_spot = (to_spot & ~0x4000u) | (in_defense & 1u) << 14;

    uint32_t face_up = CALL(Card_IsFaceUp, to_player, to_zone, (to_spot >> 6) & 0xffu);
    to_spot = (to_spot & ~0x8000u) | (face_up & 1u) << 15;

    uint32_t from_stack = ORIG_STACK(uint32_t, 0x14);
    uint32_t from_slot = (from_stack & 0xffff0000u) | (from_spot & 0xffffu);

    CALL(CardAnim_MoveToPlace, Moving_Card & 0xfffu, &from_slot, &to_spot);

    NEXT_STEP();
}
