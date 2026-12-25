#include "../cards.h"

/* runs a step of what the player is being asked to do; 0 if there's nothing */
#define JOB GAME_VAR(uint16_t, Question_State)   /* 1 asked over the net, 2 going on, 4 which player, then what it is */
GAME_FN(0x5bc9b0, CDECLCALL, uint32_t, Question_Run, (void))
{
    uint32_t done, player = JOB >> 2 & 1, a = GAME_VAR(uint16_t, Question_Arg), b = GAME_VAR(uint16_t, Question_Arg2);
#define MINE ((JOB >> 2 & 1) == (GAME_VAR(uint8_t, Duel_Seats) & 1))
    if (!(JOB & 2)) return 0;
    if (JOB & 1 && !MINE) done = GAME_VAR(uint32_t, Pending_Questions) >> 14 & 1;
    else switch (JOB >> 3 & 0x3f) {
    case 1: done = CALL(Ask_Discard, player, a, b & 1, b & 2); break;
    case 2: done = CALL(Ask_DiscardCost, player, a, b & 1, b & 4, b & 8); break;
    case 3: done = CALL(Ask_DiscardRandom, player, a, b); break;
    case 4: done = CALL(Ask_RandomHandCard, player, a, b); break;
    case 5: done = CALL(Ask_OpponentsHandCard, player); break;
    case 6: done = CALL(Ask_HandCard, player, a); break;
    case 7: done = CALL(Ask_ViewOpponentsDeck, player); break;
    case 8: done = CALL(Ask_Tribute, player, a, b); break;
    case 9: done = CALL(Ask_MonsterType, player, a); break;
    case 10: done = CALL(Ask_Attribute, player, a); break;
    case 11: done = CALL(Ask_PickFromList, player, a); break;
    case 12: done = CALL(Ask_SummonFromGrave, player, a, b); break;
    case 13: done = CALL(Ask_YesNo, player, a, b); break;
    case 14: done = CALL(Battle_FinishFight, player, a); break;
    default: return 0;
    }
    if (done) {
        if (JOB & 1 && MINE) CALL(Net_Send, 0xf0a2, 0xa57822, 0x10);
        JOB &= ~2;
    }
    return 1;
}
