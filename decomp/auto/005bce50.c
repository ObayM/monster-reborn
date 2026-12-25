#include "../types/duel.h"

/* adds to a discard-random question that is already running instead of asking again */
GAME_FN(0x5bce50, CDECLCALL, uint32_t, Question_DiscardRandom, (uint32_t player, uint32_t count, uint32_t amount))
{
    Question *question = &DUEL.question;
    if (question->is_open && question->player == player && question->what == QUESTION_DISCARD_RANDOM) {
        question->args[1] += (uint16_t)amount;
        return amount & 0xffff;
    }
    return CALL(Question_Ask, player, QUESTION_DISCARD_RANDOM, count, amount);
}
