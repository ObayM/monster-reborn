/* Animated commands: graveyard, card info */
#include "../cards.h"
#include "../types/std.h"

/* shows the event's card in the panel at the side of the duel screen */
GAME_FN(0x407120, CDECLCALL, uint32_t, Command_ShowCardInfo, (void)) {
    uint32_t id = CALL(Card_FromKind, Event_Arg1);
    void *panel = (void *)((uint32_t)DuelField_Instance + 0x3c);
    VCALL(panel, 0x24, id & 0xffff);
    Command_State &= ~0x4000;
    return Command_State;
}

/* Shows the grave card the event names: if it isn't the grave's top card yet, brings it there and animates the pile */
static void animate_grave_top(uint32_t player, uint32_t id)
{
    uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);
    CALL(Pile_StartNewTop, pile, id);
    void *field_pile = (uint8_t *)DuelField_Instance + 0x3c;
    VCALL(field_pile, 0x24, id);
}

GAME_FN(0x407160, CDECLCALL, void, Command_ShowGraveCard, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, Event_Arg1) & 0xffff;
    uint32_t serial = Event_Arg2 & 0xffff;
    uint32_t state = STEP;

    if (state == 0) {
        if (serial != 0) {
            Player *self = PLAYER_OF(player);
            if (Card_Serial(self->grave[self->grave_count - 1].word) != serial) {
                CALL(Grave_BringSerialToTop, player, serial);
                CALL(Sound_PlayMenu, 7);
                animate_grave_top(player, id);
            }
        } else {
            uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);
            if (FIELD(uint32_t, pile, 0x10) != id) {
                CALL(Grave_BringToTop, player, id);
                CALL(Sound_PlayMenu, 7);
                animate_grave_top(player, id);
            }
        }
        NEXT_STEP();
    } else if (state != 1) {
        return;
    }

    if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0)
        END_COMMAND();
}

/* Event command: the top card of a graveyard is put down in a spell zone */
GAME_FN(0x4072b0, CDECLCALL, void, Command_GraveCardToSpell, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, ARG(1)) & 0xffff;
    uint32_t args = Event_Arg2;
    uint32_t target = args & 0xff;
    uint32_t slot = (args >> 8) & 0xff;

    switch (STEP) {
    case 0: {
        void *pile = (void *)CALL(CardViews_GetPile, player, PLACE_GRAVE);
        if (FIELD(uint32_t, pile, 0x10) != id) {
            CALL(Grave_BringToTop, player, id);
            CALL(Sound_PlayMenu, 7);
            pile = (void *)CALL(CardViews_GetPile, player, PLACE_GRAVE);
            CALL(Pile_StartNewTop, pile, id);
        }
        NEXT_STEP();
        return;
    }
    case 1:
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0) {
            uint32_t grave_count = PLAYER_OF(player)->grave_count;
            CALL(Grave_TakeAt, player, grave_count - 1, &Moving_Card);
            uint16_t from = SPOT(player, PLACE_GRAVE, 1) | 0x8000;
            uint16_t to = SPOT(target, PLACE_SPELL, slot % 5) | 0x8000;
            show_move(Moving_Card, from, to);
            NEXT_STEP();
        }
        return;
    case 2:
        CALL(Place_PutSpell, target, slot, &Moving_Card, 1);
        END_COMMAND();
    }
}

/* one entry of the duel screen's list of dialogs */
typedef struct DialogNode {
    uint32_t unused;        /* 0x00 */
    void *dialog;           /* 0x04 */
    uint32_t tail[2];       /* 0x08 */
} DialogNode;

/* the two pointers the duel screen keeps its dialogs between */
typedef struct DialogList {
    DialogNode *first;      /* 0x132c */
    DialogNode *end;        /* 0x1330  one past the last entry */
} DialogList;

/* runs the duel screen's reaction to a changed card once, then waits while any of its dialogs is busy with it */
GAME_FN(0x407440, CDECLCALL, void, Command_ReactToCardChange, (void)) {
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, current >> 16) & 0xffff;
    uint32_t place = Event_Arg2 & 0xffff;
    uint8_t state = Command_State;

    if ((state & 0x7f) == 0) {
        uint32_t kind = CALL(Card_Kind, id) & 0xffff;
        CALL(Reaction_OnCardChanged, player, kind, place);
        uint32_t next = Command_State;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
    }

    DialogList *dialogs = &FIELD(DialogList, (void *)(uintptr_t)DuelField_Instance, 0x132c);
    for (DialogNode *node = dialogs->first; node != dialogs->end; node++)
        if ((uint8_t)VCALL(node->dialog, 0x04))     /* the dialog is still busy with the card */
            return;

    END_COMMAND();
}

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
