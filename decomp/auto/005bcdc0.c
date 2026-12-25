#include "../types/duel.h"

GAME_FN(0x5bcdc0, CDECLCALL, uint32_t, Question_Discard, (uint32_t player, uint32_t count, uint32_t flag1, uint32_t flag2))
{
    uint32_t flags;
    if (count == 0) return 0;
    flags = 0;
    if (flag1) flags = 1;
    if (flag2) flags |= 2;
    return CALL(Question_Ask, player, QUESTION_DISCARD, count, flags);
}
