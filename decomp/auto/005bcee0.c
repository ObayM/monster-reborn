#include "../types/duel.h"

GAME_FN(0x5bcee0, CDECLCALL, uint32_t, Question_HandCard, (uint32_t player, uint32_t value)) {
    return CALL(Question_Ask, player, QUESTION_HAND_CARD, value, 0);
}
