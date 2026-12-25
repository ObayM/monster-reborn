#include "../decomp.h"

GAME_FN(0x5bcea0, CDECLCALL, uint32_t, Question_RandomHandCard, (uint32_t a, uint32_t b))
{
    return CALL(Question_Ask, a, 4, 0, b);
}
