#include "../decomp.h"

GAME_FN(0x5bd030, CDECLCALL, uint32_t, Question_FinishFight, (uint32_t a))
{
    return CALL(Question_Ask, GAME_VAR(uint8_t, Duel_Phase) & 1, 0xe, a, 0);
}
