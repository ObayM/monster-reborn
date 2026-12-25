#include "../types/events.h"

/* Painful Choice: four cards from the top of the deck are shown and the other player picks one to go back on top */
GAME_FN(0x589eb0, CDECLCALL, uint16_t, Run_PainfulChoice, (Effect *effect, uint32_t cause)) {
    if (FIELD(uint8_t, effect, 4) & 4)      /* the effect is negated */
        return 0;

    switch (Ask_RunStep) {
    case 100:
        CALL(Event_Post, EVENT_SHUFFLE_DECK | (((uint32_t)effect->from << 15) & 0xffff), 1, 0, 0);
        return 99;

    case 122: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Deck_DiscardTop, player, 4, 0);
        return 100;
    }

    case 123: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t kind = CALL(Card_Kind, Question_Result);
        CALL(CardBank_FindAndPost, player, kind);
        kind = CALL(Card_Kind, Question_Result);
        CALL(Event_Post, (kind & 0xffff0000) | (((uint32_t)effect->from << 15) & 0xffff) | EVENT_SHOW_HAND_CARD,
             kind, GAME_VAR(uint8_t, ADDR(Player_HandCount) + player * 0xd44), 0);
        return 122;
    }

    case 124: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t computer = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
        if (((computer >> player) & 1) == 0) {
            uint32_t name = CALL(Card_Name, Question_Result);
            char text[256];
            CALL(Format_ExpandString, text, 0x108, name);
            CALL(Dialog_SetText, text);
        }
        return 123;
    }

    case 125: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t deck = ADDR(Player_Deck) + player * 0xd44;
        uint16_t picked[6];
        for (int i = 0; i < 6; ++i)
            picked[i] = (uint16_t)(GAME_VAR(uint16_t, deck + i * 4) & 0xfff);
        CALL(Question_PickFromList, 1 - player, effect->id, picked, 5);
        return 124;
    }

    case 126: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        CALL(Deck_PutPickedOnTop, player);
        return 125;
    }

    case 127: {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t kind = (uint16_t)CALL(Card_Kind, effect->id);
        CALL(Selection_Open, player, 0xb, kind, 0);
        return 126;
    }

    case 128:
        if (CALL(CanUse_PainfulChoice, effect, cause, 0) != 0) {
            uint32_t player = FIELD(uint8_t, effect, 2) & 1;
            uint32_t computer = (GAME_VAR(uint32_t, ADDR(Duel_Seats)) >> 1) & 3;
            if (((computer >> player) & 1) == 0)
                CALL(Dialog_SetText, 0x2b);
            return 127;
        }
        return 0;

    default:
        return 0;
    }
}
