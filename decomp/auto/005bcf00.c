#include "../types/duel.h"

GAME_FN(0x5bcf00, CDECLCALL, uint32_t, Question_Tribute, (uint32_t player, uint32_t first, uint32_t second)) {
    return CALL(Question_Ask, player, QUESTION_TRIBUTE, first, second);
}
