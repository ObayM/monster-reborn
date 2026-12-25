#include "../types/events.h"

/* what the question carries along and what the players' answers come back into */
struct GraveAsk {
    uint16_t card;          /* 0x00 the monster that may be summoned */
    uint8_t player;         /* 0x02 bit 0: with the round count, who is asked */
    uint8_t unknown3;
    uint16_t info;          /* 0x04 bits 5..12 go with the question, bit 15: an answer was stored */
    uint16_t answer[2][2];  /* 0x06 both players' picks, the two halves of the picked card word */
};

// Asks both players in turn to special summon a monster from their own graveyard.
GAME_FN(0x595ac0, CDECLCALL, uint32_t, Ask_GraveCardForBoth, (struct GraveAsk *ask)) {
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint32_t player = (ask->player & 1u) ^ (state >> 8);   /* the byte above the step counts the rounds */
    uint32_t step = state & 0xff;

    switch (step) {
    case 0:
        ask->info &= 0x1fff;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) &= 0xff;    /* forget the round count */
        break;

    case 1:
        if (CALL(Field_CountFreeZones, player) != 0 && CALL(Player_CanSpecialSummon, player) != 0) {
            uint32_t kind = CALL(Card_Kind, ask->card);
            if (CALL(Selection_Build, player, kind, (ask->info & 0x1fe0) >> 5) != 0) {
                CALL(Question_SummonFromGrave, player, ask->card, (ask->info & 0x1fe0) >> 5);
                Ask_TargetStep += 1;
                return 0;
            }
        }
        GAME_VAR(uint32_t, ADDR(Question_Result2)) &= 0xffff0000u;   /* nothing was picked */
        Question_Result = 0;
        Ask_TargetStep += 2;
        return 0;

    case 2: {
        /* the pick comes back as a card word split over the two result globals */
        uint32_t picked = Question_Result | (uint32_t)Question_Result2 << 16;
        uint32_t kind = CALL(Card_Kind, picked & 0xfff);

        CALL(Event_Post, EVENT_OF(player, EVENT_SHOW_GRAVE_CARD), kind, Card_Serial(picked), 0);
        CALL(Event_Post, EVENT_OF(player, EVENT_LOOK_AT_CARD), player, PLACE_GRAVE, 0);
        break;
    }

    case 3:
        ask->answer[player][0] = Question_Result;
        ask->answer[player][1] = Question_Result2;
        ask->info = (ask->info & 0x1fff) | 0x8000;

        state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        uint32_t next_round = (state & 0xff00u) + 0x100u;
        uint32_t old_step = Ask_TargetStep;
        uint32_t mixed = next_round ^ old_step;

        if ((mixed & 0xff00u) < 0x200u) {   /* the round count started at 0 or wrapped past 0xff */
            state = (((next_round >> 8) & 0xffu) << 8) | 1u;
        } else {
            state = mixed ^ (((old_step + 1u) ^ old_step) & 0xffu);
        }
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = state;
        return 0;

    default:
        return 1;
    }

    Ask_TargetStep += 1;
    return 0;
}
