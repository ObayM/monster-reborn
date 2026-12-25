#include "../types/events.h"

// Asks both players in turn to special summon a monster from their own graveyard.
GAME_FN(0x595ac0, CDECLCALL, uint32_t, Ask_GraveCardForBoth, (uint16_t *request)) {
    uint16_t state = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
    uint32_t player = (FIELD(uint8_t, request, 2) & 1u) ^ (uint32_t)(state >> 8);   /* the byte above the step counts the rounds */
    uint32_t step = (uint32_t)(state & 0xffu);
    uint32_t kind;

    switch (step) {
    case 0:
        request[2] = (uint16_t)(request[2] & 0x1fff);
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) & 0xff);
        break;

    case 1:
        if (CALL(Field_CountFreeZones, player) != 0 &&
            CALL(Player_CanSpecialSummon, player) != 0) {
            kind = CALL(Card_Kind, (uint32_t)*request);
            if (CALL(Selection_Build, player, kind, (uint32_t)(((uint16_t)request[2] & 0x1fe0) >> 5)) != 0) {
                CALL(Question_SummonFromGrave, player, (uint32_t)*request,
                           (uint32_t)(((uint16_t)request[2] & 0x1fe0) >> 5));
                Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1u);
                return 0;
            }
        }
        GAME_VAR(uint32_t, ADDR(Question_Result2)) = GAME_VAR(uint32_t, ADDR(Question_Result2)) & 0xffff0000u;
        Question_Result = 0;
        Ask_TargetStep = (uint8_t)(Ask_TargetStep + 2u);
        return 0;

    case 2: {
        /* the pick comes back as a card word split over the two result globals */
        uint32_t flag = (player != 0) ? 0x8000u : 0u;
        uint32_t low = Question_Result;
        uint32_t high = GAME_VAR(uint32_t, ADDR(Question_Result2));

        kind = CALL(Card_Kind, low & 0xfffu);
        CALL(Event_Post, flag | EVENT_SHOW_GRAVE_CARD, kind,
                   ((low & 0x1000u) >> 0xc) + (((high & 0xffffu) >> 8) & 0x7fu) * 2u, 0);
        CALL(Event_Post, flag | EVENT_LOOK_AT_CARD, player, PLACE_GRAVE, 0);
        break;
    }

    case 3: {
        request[player * 2u + 3u] = Question_Result;
        request[player * 2u + 4u] = Question_Result2;
        request[2] = (uint16_t)((request[2] & 0x1fff) | 0x8000u);

        uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_TargetStep));
        uint32_t next_round = (word & 0xff00u) + 0x100u;
        uint32_t old_step = (uint32_t)Ask_TargetStep;
        uint32_t mixed = next_round ^ old_step;

        if ((mixed & 0xff00u) < 0x200u) {   /* the round count started at 0 or wrapped past 0xff */
            GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (uint16_t)((((next_round >> 8) & 0xffu) << 8) | 1u);
            return 0;
        }

        uint32_t carry = ((old_step + 1u) ^ old_step) & 0xffu;
        GAME_VAR(uint16_t, ADDR(Ask_TargetStep)) = (uint16_t)((uint16_t)mixed ^ (uint16_t)carry);
        return 0;
    }

    default:
        return 1;
    }

    Ask_TargetStep = (uint8_t)(Ask_TargetStep + 1u);
    return 0;
}
