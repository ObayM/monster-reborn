#include "../types/duel.h"

GAME_FN(0x5bcfc0, CDECLCALL, uint32_t, Question_SummonFromGrave, (uint32_t player, uint32_t first, uint32_t second)) {
    return CALL(Question_Ask, player, QUESTION_SUMMON_FROM_GRAVE, first, second);
}
