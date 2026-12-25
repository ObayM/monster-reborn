#include "../types/duel.h"

/* asks a player one of the questions, keeping the step and the over-the-net mark */
GAME_FN(0x5bcc70, CDECLCALL, uint32_t, Question_Ask, (uint32_t player, uint32_t what, uint32_t arg1, uint32_t arg2))
{
    Question *question = &DUEL.question;
    question->args[1] = (uint16_t)arg2;
    question->what = what;
    question->player = player;
    question->args[0] = (uint16_t)arg1;
    return CALL(Question_Start);
}
