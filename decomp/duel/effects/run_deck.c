/* Effects that search or change a deck */
#include "../../cards.h"
#include "../../types/chain.h"
#include "../../types/cursor.h"

/* the arguments of the command that asks which monster to take from the Deck */
typedef struct SearchCommand {
    uint16_t card;    /* 0x00  the monster to look for */
    uint16_t player;  /* 0x02  bit 0: whose turn it is to pick */
    uint8_t  flags;   /* 0x04 */
} SearchCommand;
_Static_assert(offsetof(SearchCommand, card) == 0 && offsetof(SearchCommand, player) == 2 && offsetof(SearchCommand, flags) == 4, "SearchCommand");

/* carries the "add a monster from the Deck" question one step further */
GAME_FN(0x583d20, CDECLCALL, uint16_t, Run_SearchMonster, (SearchCommand *cmd)) {
    uint32_t step, player, seats;

    if ((cmd->flags & 4) != 0)
        return 0;

    step = Ask_RunStep;
    if ((uint32_t)(step - 0x64) > 0x1c)
        return 0;

    player = (uint32_t)(cmd->player & 1);

    switch (step) {
    case 0x64:
        CALL(Event_Post, (player << 15) | 0x60, 0, 0, 0);
        return 1;
    case 0x78:
        CALL(Question_ViewOpponentsDeck, 1 - player);
        return 0x64;
    case 0x7e: {
        uint32_t entry, word, kind, id;
        uint8_t hand_count;
        entry = CALL(Table_GetEntry);
        word = *(uint16_t *)(uintptr_t)entry;
        kind = CALL(Card_Kind, word & 0xfff);
        if (CALL(CardBank_FindAndPost, cmd->player & 1u, kind) != 0) {
            entry = CALL(Table_GetEntry);
            word = *(uint16_t *)(uintptr_t)entry;
            id = word & 0xfff;
            CALL(Event_ShowFlip, cmd->player & 1u, id);
            hand_count = ((uint8_t *)&Player_HandCount)[(cmd->player & 1u) * 0xd44];
            entry = CALL(Table_GetEntry);
            word = *(uint16_t *)(uintptr_t)entry;
            kind = CALL(Card_Kind, word & 0xfff);
            CALL(Event_Post, ((cmd->player & 1u) << 15) | 0x1f, kind, (uint32_t)hand_count, 0);
        }
        return 0x64;
    }
    case 0x7f: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->card);
        CALL(Selection_Open, player, 6, kind & 0xffff, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t kind = CALL(Card_Kind, (uint32_t)cmd->card);
        if (CALL(Selection_Build, player, kind, 0) == 0) {
            seats = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
            if ((~((uint8_t)(seats >> (cmd->player & 1u))) & 1) != 0)
                CALL(Dialog_SetText, STR(0x15, "There are no cards to be added from your Deck."));
            return 0x78;
        }
        seats = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
        if (((seats >> (int8_t)(cmd->player & 1)) & 1) != 0) {
            CALL(Cpu_PickCard, cmd->player & 1u, (uint32_t)cmd->card, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x16, "Please select a monster in the list to be added to your hand from your Deck."));
        return 0x7f;
    }
    default:
        return 0;
    }
}

/* Shuffles the deck of the player the effect belongs to */
GAME_FN(0x584360, CDECLCALL, uint32_t, Run_ShuffleDeck, (Effect *effect)) {
    uint32_t result = (uint32_t)(uintptr_t)effect;
    if (!effect->negated) {
        uint32_t arg = ((uint32_t)(uintptr_t)effect & 0xffff0000u)
                     | EVENT_OF(effect->player, EVENT_SHUFFLE_DECK);
        result = CALL(Event_Post, arg, 0, 0, 0);
    }
    return result & 0xffff0000u;
}

/* Big Eye's effect: pick a card of the deck and put it on top of it */
GAME_FN(0x584390, CDECLCALL, uint16_t, Run_BigEye, (Effect *effect)) {
    uint8_t step = Ask_RunStep;

    if (step == 0x7e) {
        CALL(Deck_PutPickedOnTop, effect->player);
        return 0;
    }
    if (step == 0x7f) {
        CALL(Selection_Open, effect->player, 0xb, KIND_BIG_EYE, 0);
        return 0x7e;
    }
    if (step == 0x80) {
        uint32_t player = effect->player;
        if (PLAYER_OF(player)->deck_count != 0 && !IS_COMPUTER(player)) {
            CALL(Dialog_SetText, 0xf5);     /* "Switch the order of your cards." */
            CALL(Dialog_SetKind, DIALOG_MESSAGE, 0);
            return 0x7f;
        }
    }
    return 0;
}

typedef struct EventSlot EventSlot;

struct EventSlot {
    uint16_t id;      /* 0x00 */
    uint16_t place;   /* 0x02  bit 0 the player, bits 1 to 5 the place */
    uint8_t flags;    /* 0x04 */
};
_Static_assert(offsetof(EventSlot, id) == 0 &&
               offsetof(EventSlot, place) == 2 &&
               offsetof(EventSlot, flags) == 4, "EventSlot");

/* asks for a monster and sends every card of its kind to the graveyard */
GAME_FN(0x585640, CDECLCALL, uint16_t, Run_GaleDogra, (EventSlot *item)) {
    if (item->flags & 4)
        return 0;

    uint8_t step = Ask_RunStep;

    if (step == 0x7e) {   /* the card has been picked, send its kind to the graveyard */
        uint32_t entry = CALL(Table_GetEntry);
        uint32_t kind = (uint16_t)CALL(Card_Kind, *(uint16_t *)(uintptr_t)entry & 0xfff);
        CALL(Deck_SendKindToGrave, item->place & 1, kind, 0, 0);
        return 0;
    }

    if (step == 0x7f) {   /* ask the player to pick a card */
        uint32_t kind = (uint16_t)CALL(Card_Kind, item->id);
        CALL(Selection_Open, item->place & 1, 6, kind, 0);
        return 0x7e;
    }

    if (step == 0x80) {
        uint32_t player = item->place & 1;
        if (PLAYER_OF(player)->fusion_count == 0)
            return 0;
        if (COMPUTER(player)) {
            CALL(Cpu_PickCard, player, item->id, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x1b);
        return 0x7f;
    }

    return 0;
}

/* Needle Worm: the other player's top five deck cards go to the graveyard */
GAME_FN(0x585e40, CDECLCALL, uint32_t, Run_NeedleWorm, (Effect *effect)) {
    if (effect->negated)
        return (uint32_t)effect & 0xffff0000u;
    return CALL(Deck_DiscardTop, 1 - effect->player, 5, 1) & 0xffff0000u;
}

/* turns a face-down card of the other player up and right back down, then marks its effect ready */
GAME_FN(0x585e70, CDECLCALL, uint16_t, Run_Milla, (Effect *effect)) {
    if (effect->negated)
        return 0;

    uint8_t *card = (uint8_t *)effect;
    if (CALL(Effect_TargetIsThere, card, 0, &effect) == 0)   /* the argument's slot gets the result */
        return 0;

    uint32_t spot = (uint32_t)effect;
    uint32_t player = spot & 0xff;
    uint32_t place = spot >> 8 & 0xff;
    uint32_t place_offset = place * 0x90 + (player & 1) * 0xd44;

    uint32_t card_id = (uint32_t)(*(uint16_t *)((uint8_t *)ADDR(Place_Card) + place_offset)) & 0xfff;
    if (card_id == 0)
        return 0;
    /* the target belongs to the player who used this effect */
    if (player == (uint32_t)(*(uint8_t *)(card + 2) & 1u))
        return 0;
    if (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + place_offset) & 2u)   /* already face up */
        return 0;

    CALL(Place_Reveal, player, place, 1);
    CALL(Event_ShowFlip, player, card_id);
    CALL(Event_Post, EVENT_OF(player, EVENT_WAIT), 15, 0, 0);
    uint32_t revealed = CALL(Place_Reveal, player, place, 0);

    uint32_t from = (uint32_t)*(uint16_t *)(card + 2);
    uint32_t effect_place = ((from & 0xff) >> 1) & 0x1f;
    uint32_t event_arg = ((revealed & 0xffff0000u) | from) << 15 | EVENT_SET_EFFECT_READY;
    uint32_t posted = CALL(Event_Post, event_arg, effect_place, 0, 0);
    return posted & 0xffff0000u;
}

/* Parasite Paracide hides in the other player's deck; when it's drawn it summons itself from the hand and bites */
GAME_FN(0x5875a0, CDECLCALL, uint16_t, Run_ParasiteParacide, (Effect *effect)) {
    uint32_t owner = effect->player;
    if (effect->part != 2) {
        Place *here = PLACE_OF(owner, effect->place);
        if (here->card.id != effect->id || !here->face_up) return 0;
        CALL(Player_AddMark, 1 - owner, effect->id, (effect->flags >> 5 & 0xff) << 8 | LINK_CONTROL_MARK);
        CALL(Place_SendToOtherDeckBy, effect, effect->player, effect->place);
        send_message((1 - effect->player) << 15 | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 0;
    }
    switch (Ask_RunStep) {
    case 0x80: {
        int32_t index = CALL(Hand_FindSerial, owner, effect->flags >> 5 & 0xff);
        if (index < 0) return 0;
        if (CALL(Field_CountFreeZones, effect->player) && CALL(Player_CanSpecialSummon, effect->player)) {
            GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (index & 0xff) << 8 | Ask_RunStep;
            return 0x7f;
        }
        CALL(Hand_DestroyCard, effect->player, index, &PLAYER_OF(effect->player)->hand[index], 0);
        return 0;
    }
    case 0x7f: {
        uint8_t place = CALL(Field_FindFreeZone, owner);
        uint32_t index = Ask_RunCount;
        Card *hand_card = &PLAYER_OF(effect->player)->hand[index];
        GAME_VAR(uint8_t, ADDR(Ask_CostStep)) = place;
        CALL(Summon_Special, effect->player, hand_card, 1, 1, 1, PLACE_HAND, index);
        return 0x7e;
    }
    case 0x7e:
        CALL(Event_AddLink, owner, effect->id, GAME_VAR(uint8_t, ADDR(Ask_CostStep)) << 8 | owner, owner << 8 | LINK_CONTROL_MARK);
        CALL(Player_TakeDamage, effect->player, 1000);
    }
    return 0;
}

/* Ancient Telescope: look at the cards on top of the other player's deck */
GAME_FN(0x588d30, CDECLCALL, uint32_t, Run_AncientTelescope, (Effect *effect)) {
    if (effect->negated) return 0;
    if (PLAYER_OF(1 - effect->player)->deck_count == 0) return 0;
    uint32_t kind = CALL(Card_Kind, effect->id);
    uint32_t result = CALL(Selection_Open, effect->player, 5, kind & 0xffff, 0);
    return result & 0xffff0000;
}

/* look for a kind of card in the player's deck; if it's there, show it arriving in the hand */
static uint32_t FusionSage_AddFromDeck(Effect *effect, uint32_t kind)
{
    uint32_t player = effect->player;
    if (CALL(CardBank_FindAndPost, player, kind) == 0) return 0;
    uint32_t word = effect->from;
    CALL(Event_Post, (word << 15) | EVENT_SHOW_HAND_CARD, kind, PLAYER_OF(player)->hand_count, 0);
    return 1;
}

/* Fusion Sage: add Polymerization from the deck to the hand */
GAME_FN(0x5892d0, CDECLCALL, uint16_t, Run_FusionSage, (Effect *effect)) {
    uint32_t step = Ask_RunStep;

    if (step == 0x64) {
        CALL(Event_Post, ((effect->from & 1) << 15) | EVENT_SHUFFLE_DECK, 0, 0, 0);
        return 1;
    }

    if (step != 0x80) return 0;

    if (FusionSage_AddFromDeck(effect, KIND_POLYMERIZATION)) return 100;
    if (FusionSage_AddFromDeck(effect, KIND_SUPER_POLYMERIZATION)) return 100;

    if (!IS_COMPUTER(effect->player))
        CALL(Dialog_SetText, 0x15);     /* "There are no cards to be added from your Deck." */
    return 100;
}

/* One step of the command that searches the deck for a card; returns the step to run next */
typedef struct Cmd Cmd;

struct Cmd {
    uint16_t card;          /* 0x00  the card to look for */
    union {
        uint16_t w1;        /* 0x02  bit 0: whose deck to search, the rest is not used */
        struct {
            uint8_t player; /*       the same bit, read as a byte by most steps */
            uint8_t other;
        };
    };
    uint8_t flags;          /* 0x04  bit 2: the search is over */
};
_Static_assert(offsetof(Cmd, card) == 0 && offsetof(Cmd, w1) == 2 && offsetof(Cmd, flags) == 4, "Cmd");

GAME_FN(0x58add0, CDECLCALL, uint16_t, Run_SearchDeck, (Cmd *cmd)) {
    if (cmd->flags & 4) return 0;

    uint32_t step = (uint32_t)Ask_RunStep - 0x7cu;
    if (step > 4) return 0;

    switch (step) {
    case 0: {   /* 0x7c: the card is out of the deck, shuffle it and be done */
        uint32_t number = (((uint32_t)cmd->w1 & 1u) << 15) | EVENT_SHUFFLE_DECK;
        CALL(Event_Post, number, 1u, 0u, 0u);
        return 1;
    }
    case 1: {   /* 0x7d: look for the card in the deck, show it when it turns up */
        uint16_t *entry = (uint16_t *)CALL(Table_GetEntry);
        uint32_t kind = CALL(Card_Kind, *entry & 0xfffu);
        if (CALL(CardBank_FindAndPost, cmd->player & 1u, kind)) {
            entry = (uint16_t *)CALL(Table_GetEntry);
            CALL(Event_ShowFlip, cmd->player & 1u, *entry & 0xfffu);
            uint32_t hand_count = PLAYER_OF(cmd->player)->hand_count;
            entry = (uint16_t *)CALL(Table_GetEntry);
            kind = CALL(Card_Kind, *entry & 0xfffu);
            CALL(Event_Post, (((uint32_t)cmd->w1 & 1u) << 15) | EVENT_SHOW_HAND_CARD, kind, hand_count, 0u);
        }
        return 0x7c;
    }
    case 2: {   /* 0x7e: open the list of cards to pick from */
        uint32_t kind = (uint16_t)CALL(Card_Kind, cmd->card);
        CALL(Selection_Open, cmd->player & 1u, 6u, kind, 0u);
        return 0x7d;
    }
    case 3: {   /* 0x7f: the answer to the question whether to search again */
        if (Dialog_Answer != 0) {
            CALL(Dialog_SetText, 0x33u);
            return 0x7e;
        }
        return 0;
    }
    case 4: {   /* 0x80: offer every matching card of the deck */
        uint32_t kind = CALL(Card_Kind, cmd->card);
        if (CALL(Selection_Build, cmd->player & 1u, kind, 0u)) {
            uint32_t player = cmd->w1 & 1u;
            uint32_t computer_bits = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u;
            if (((computer_bits >> (player & 31u)) & 1u) != 0) {
                CALL(Cpu_PickCard, cmd->player & 1u, cmd->card, 0u);
                return 0x7d;
            }
            uint32_t kind2 = (uint16_t)CALL(Card_Kind, cmd->card);
            uint32_t text;
            if (kind2 == KIND_SENJU_OF_THE_THOUSAND_HANDS) text = 0x31u;
            else if (kind2 == KIND_SONIC_BIRD) text = 0x32u;
            else return 0;
            CALL(Dialog_SetText, text);
            CALL(Dialog_SetKind, DIALOG_YES_NO, 0u);
            return 0x7f;
        } else {
            uint32_t player = cmd->w1 & 1u;
            uint32_t computer_bits = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3u;
            if (((computer_bits >> (player & 31u)) & 1u) == 0) {
                CALL(Dialog_SetText, 0x15u);
                return 1;
            }
            return 0;
        }
    }
    }
    return 0;
}

/* Berfomet: asks whether to add Gazelle the King of Mythical Beasts from the deck to the hand */
GAME_FN(0x58e3a0, CDECLCALL, uint32_t, Run_Berfomet, (Effect *effect)) {
    uint8_t step = CHAIN_STATE.run_step;

    if (step == 0x7f) {
        if (Dialog_Answer == 0) {
            return 0;
        }
        if (CALL(CardBank_FindAndPost, effect->player, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS) == 0) {
            return 0;
        }
        uint16_t from = effect->from;
        CALL(Event_Post, ((uint32_t)from << 15) | 0x1f, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS, PLAYER_OF(from)->hand_count, 0);
        from = effect->from;
        uint32_t posted = CALL(Event_Post, ((from & 1) << 15) | 0x60, 0, 0, 0);
        return posted & 0xffff0000u;
    }

    if (step == 0x80) {
        uint32_t picked = CALL(Selection_Build, effect->player, KIND_BERFOMET, 0);
        if (picked == 0) {
            return 0;
        }
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 1;
            return (picked & 0xffff0000u) | 0x7f;
        }
        char text[0x100];
        uint32_t id = CALL(Card_FromKind, KIND_GAZELLE_THE_KING_OF_MYTHICAL_BEASTS);
        CALL(Format_ExpandString, text, 0x41, CALL(Card_Name, id));
        CALL(Dialog_SetText, text);
        uint32_t asked = CALL(Dialog_SetKind, 1, 0);
        return (asked & 0xffff0000u) | 0x7f;
    }

    return ((uint32_t)step - 0x80u) & 0xffff0000u;
}

/* Offers to put Parasite Paracide on top of a player's deck; the player at the screen gets asked first */
typedef struct CardAction CardAction;

struct CardAction {
    uint16_t cardId; /* 0x00 */
    uint16_t flags;  /* 0x02  which player the card is used on */
    uint8_t mode;    /* 0x04 */
};
_Static_assert(offsetof(CardAction, cardId) == 0 &&
               offsetof(CardAction, flags) == 2 &&
               offsetof(CardAction, mode) == 4, "CardAction");

GAME_FN(0x58f640, CDECLCALL, uint16_t, Run_DrillBug, (CardAction *action)) {
    uint8_t buffer[256];

    if (action->mode & 4) return 0;

    if (Ask_RunStep != 0x80) {
        if (Dialog_Answer != 0) {
            uint32_t kind = CALL(Card_Kind, action->cardId);
            uint32_t picked = CALL(Selection_Build, action->flags & 1, kind, 0);
            if (picked != 0) {
                uint32_t player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHUFFLE_DECK, 1, 0, 0);

                uint32_t card = Selection_Cards;
                uint32_t serial = ((card >> 12) & 1) + ((card >> 24) & 0x7f) * 2;
                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_BRING_TO_DECK_TOP, PLACE_DECK, serial, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHOW_TOP_CARD, KIND_PARASITE_PARACIDE, PLACE_DECK, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_WAIT, 15, 0, 0);

                player = action->flags & 1;
                CALL(Event_Post, (player << 15) | EVENT_SHOW_TOP_CARD, KIND_PARASITE_PARACIDE, PLACE_DECK, 0);
            }
        }
        return 0;
    }

    uint32_t kind = CALL(Card_Kind, action->cardId);
    if (CALL(Selection_Build, action->flags & 1, kind, 0) == 0) return 0;

    uint8_t seats = Duel_Seats;
    uint32_t player = action->flags & 1;
    uint32_t computer = (((uint32_t)seats >> 1) & 3) >> player;
    if (computer & 1) {
        Dialog_Answer = 1;
        return 0x7f;
    }

    uint32_t id = CALL(Card_FromKind, KIND_PARASITE_PARACIDE);
    uint32_t name = CALL(Card_Name, id);
    CALL(Format_ExpandString, buffer, 0x47, name);
    CALL(Dialog_SetText, buffer);
    CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
    return 0x7f;
}
