#include "../types/duel.h"

GAME_FN(0x5bd030, CDECLCALL, uint32_t, Question_FinishFight, (uint32_t value))
{
    return CALL(Question_Ask, DUEL.phase.player, QUESTION_FINISH_FIGHT, value, 0);
}
