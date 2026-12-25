#include "../types/duel.h"

GAME_FN(0x5bcea0, CDECLCALL, uint32_t, Question_RandomHandCard, (uint32_t player, uint32_t value))
{
    return CALL(Question_Ask, player, QUESTION_RANDOM_HAND_CARD, 0, value);
}
