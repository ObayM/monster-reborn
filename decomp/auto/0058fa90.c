#include "../types/events.h"

static inline uint32_t ChosenOne_Player(const Effect *effect) { return FIELD(uint8_t, effect, 2) & 1; }

/* the upper half of Ask_RunStep: which of the three picked cards it is about */
static inline uint32_t ChosenOne_Pick(void) { return GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8; }

/* shows a card of the hand. The upper half of the number is whatever the call before left there */
static inline void ChosenOne_ShowCard(Effect *effect, uint32_t left, uint32_t index) {
    uint32_t number = ((left & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
    CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
}

/* The Chosen One: three cards of the hand are picked, the other player chooses one of them at random */
GAME_FN(0x58FA90, CDECLCALL, uint16_t, Run_ChosenOne, (Effect *effect, uint32_t arg2)) {
    if (effect->negated) {
        return 0;
    }

    switch (GAME_VAR(uint16_t, ADDR(Ask_RunStep)) & 0xff) {
    case 0x76: {    /* the chosen card: summoned if it is a monster, else it goes to the graveyard */
        uint32_t index = effect->targets[ChosenOne_Pick()];
        Card *card = (Card *)CALL(Card_At, ChosenOne_Player(effect), PLACE_HAND, index);
        if (CALL(Card_IsMonster, card->id) != 0) {
            CALL(Summon_SpecialAsk, ChosenOne_Player(effect), card, 1, 0, PLACE_HAND, index);
            return 0;
        }
        CALL(Hand_SendToGrave, ChosenOne_Player(effect), card, 0);
        break;
    }

    case 0x77:  /* the other two go to the graveyard, which can move the chosen one down */
        for (uint32_t i = 0; i < 3; i++) {
            if (i == ChosenOne_Pick())
                continue;
            uint32_t card = CALL(Card_At, ChosenOne_Player(effect), PLACE_HAND, effect->targets[i]);
            CALL(Hand_SendToGrave, ChosenOne_Player(effect), card, 0);
            uint32_t pick = ChosenOne_Pick();
            effect->targets[pick] -= effect->targets[i] < effect->targets[pick];
        }
        return 0x76;

    case 0x78: {
        uint32_t index = effect->targets[ChosenOne_Pick()];
        uint32_t id = CALL(Card_IdAt, ChosenOne_Player(effect), PLACE_HAND, index);
        uint32_t name = CALL(Card_Name, id);
        char *text = (char *)guest_frame() + 0xC;
        CALL(Format_ExpandString, text, 0x108, name);
        CALL(Dialog_SetText, text);
        return 0x77;
    }

    case 0x79: {    /* find the card that was chosen from the list and show it */
        uint32_t left = 0;
        for (uint32_t i = 0; i < 3; i++) {
            left = CALL(Card_IdAt, ChosenOne_Player(effect), PLACE_HAND, effect->targets[i]);
            if ((uint16_t)left == Question_Result) {
                uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
                GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)(i << 8 | (state & 0xff));
                left = 0;
                break;
            }
        }
        ChosenOne_ShowCard(effect, left, effect->targets[ChosenOne_Pick()]);
        return 0x78;
    }

    case 0x7A: {    /* shuffle the three, then the other player chooses */
        uint16_t *last = &effect->targets[2];
        int32_t i = 2;
        do {
            int32_t j = CALL(Rand_Range, i + 1);
            uint16_t swapped = effect->targets[j];
            effect->targets[j] = *last;
            *last = swapped;
            i--;
            last--;
        } while (i > 0);
        CALL(Question_PickFromList, 1 - ChosenOne_Player(effect), effect->id, effect->targets, 3);
        return 0x79;
    }

    case 0x7B: {    /* pick the third card: a second one that is no monster */
        if (CALL(Pick_ClickedOn, 1) == 0)
            return 0x7B;
        Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
        if (CALL(Card_IsMonster, clicked->id) != 0)
            return 0x7B;
        if (Cursor_Index == effect->targets[1])
            return 0x7B;
        uint32_t confirmed = CALL(Pick_IsConfirmed);
        if (confirmed == 0)
            return 0x7B;
        uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
        effect->targets[2] = (uint16_t)Cursor_Index;
        return 0x7A;
    }

    case 0x7D: {    /* pick a card that is no monster, or cancel to pick the monster again */
        if ((Input_Pressed & 0x102) != 0)
            return 0x7E;
        if (CALL(Pick_ClickedOn, 1) == 0)
            return 0x7D;
        Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
        if (CALL(Card_IsMonster, clicked->id) != 0)
            return 0x7D;
        uint32_t confirmed = CALL(Pick_IsConfirmed);
        if (confirmed == 0)
            return 0x7D;
        uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
        effect->targets[1] = (uint16_t)Cursor_Index;
        return 0x7B;
    }

    case 0x7E: {
        uint8_t *text = (uint8_t *)guest_frame() + 0xC;
        CALL(Format_PercentD, text, 0x4B, 2);
        CALL(Dialog_SetText, text);
        return 0x7D;
    }

    case 0x7F: {    /* pick the monster */
        if ((Input_Pressed & 0x102) != 0)
            return 0x80;
        if (CALL(Pick_ClickedOn, 1) != 0) {
            Card *clicked = &PLAYER_OF(ChosenOne_Player(effect))->hand[Cursor_Index];
            uint32_t id = clicked->id;
            if (CALL(Card_IsMonster, id) != 0 && CALL(Player_CanSummonSpecially, ChosenOne_Player(effect), id) != 0) {
                uint32_t confirmed = CALL(Pick_IsConfirmed);
                if (confirmed != 0) {
                    uint32_t number = ((confirmed & 0xffff0000) | effect->from) << 15 | EVENT_LOOK_AT_CARD;
        uint32_t index = Cursor_Index;
        CALL(Event_Post, number, ChosenOne_Player(effect), (index & 0xff) << 8 | PLACE_HAND, 0);
                    effect->targets[0] = (uint16_t)Cursor_Index;
                    return 0x7E;
                }
            }
        }
        return 0x7F;
    }

    case 0x80:
        if (CALL(CanUse_ChosenOne, effect, arg2, 0) != 0) {
            CALL(Dialog_SetText, STR(0x49, "Select a @2Monster card@0 from your hand."));
            return 0x7F;
        }
        break;
    }

    return 0;
}
