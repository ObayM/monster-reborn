#include "../types/net.h"

/* runs one step of what a player is being asked to do; 0 if there is nothing to do yet */
GAME_FN(0x5bc9b0, CDECLCALL, uint32_t, Question_Run, (void))
{
    Question *question = &DUEL.question;
    uint32_t player = question->player;
    uint32_t arg1 = question->args[0], arg2 = question->args[1];
    uint32_t done;

    if (!question->is_open) return 0;
    if (question->over_net && player != SEATS.viewer) done = Pending_Questions >> 14 & 1;
    else switch (question->what) {
    case QUESTION_DISCARD:             done = CALL(Ask_Discard, player, arg1, arg2 & 1, arg2 & 2); break;
    case QUESTION_DISCARD_COST:        done = CALL(Ask_DiscardCost, player, arg1, arg2 & 1, arg2 & 4, arg2 & 8); break;
    case QUESTION_DISCARD_RANDOM:      done = CALL(Ask_DiscardRandom, player, arg1, arg2); break;
    case QUESTION_RANDOM_HAND_CARD:    done = CALL(Ask_RandomHandCard, player, arg1, arg2); break;
    case QUESTION_OPPONENTS_HAND_CARD: done = CALL(Ask_OpponentsHandCard, player); break;
    case QUESTION_HAND_CARD:           done = CALL(Ask_HandCard, player, arg1); break;
    case QUESTION_VIEW_OPPONENTS_DECK: done = CALL(Ask_ViewOpponentsDeck, player); break;
    case QUESTION_TRIBUTE:             done = CALL(Ask_Tribute, player, arg1, arg2); break;
    case QUESTION_MONSTER_TYPE:        done = CALL(Ask_MonsterType, player, arg1); break;
    case QUESTION_ATTRIBUTE:           done = CALL(Ask_Attribute, player, arg1); break;
    case QUESTION_PICK_FROM_LIST:      done = CALL(Ask_PickFromList, player, arg1); break;
    case QUESTION_SUMMON_FROM_GRAVE:   done = CALL(Ask_SummonFromGrave, player, arg1, arg2); break;
    case QUESTION_YES_NO:              done = CALL(Ask_YesNo, player, arg1, arg2); break;
    case QUESTION_FINISH_FIGHT:        done = CALL(Battle_FinishFight, player, arg1); break;
    default: return 0;
    }
    if (done) {
        if (question->over_net && question->player == SEATS.viewer)
            CALL(Net_Send, NET_ANSWER, &question->results[0], sizeof(question->results));
        question->is_open = 0;
    }
    return 1;
}
