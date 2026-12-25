#include "../types/duel.h"

GAME_FN(0x5bcec0, CDECLCALL, uint32_t, Question_OpponentsHandCard, (uint32_t player)) {
    return CALL(Question_Ask, player, QUESTION_OPPONENTS_HAND_CARD, 0, 0);
}
