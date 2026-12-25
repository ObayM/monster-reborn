#include "../decomp.h"

GAME_FN(0x5bcfc0, CDECLCALL, uint32_t, Question_SummonFromGrave, (uint32_t a, uint32_t b, uint32_t c)) {
    return CALL(Question_Ask, a, 0xc, b, c);
}
