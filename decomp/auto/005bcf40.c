#include "../types/duel.h"

GAME_FN(0x5bcf40, CDECLCALL, uint32_t, Question_YesNo, (uint32_t player, uint32_t about)) {
    return CALL(Question_Ask, player, QUESTION_YES_NO, about, 0);
}
