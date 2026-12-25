#include "../types/duel.h"

/* asks a question whose arguments are copied from a list, at most eight of them */
GAME_FN(0x5bcd60, CDECLCALL, uint32_t, Question_AskWith, (uint32_t player, uint32_t what, const void *args, uint32_t count))
{
    Question *question = &DUEL.question;
    if ((int32_t)count > 8) count = 8;
    question->what = what;
    question->player = player;
    CALL(MemCopy, question->args, args, count * 2);
    return CALL(Question_Start);
}
