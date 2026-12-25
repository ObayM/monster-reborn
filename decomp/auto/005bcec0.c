#include "../decomp.h"

GAME_FN(0x5bcec0, CDECLCALL, uint32_t, Question_OpponentsHandCard, (uint32_t p1)) {
    return CALL(Question_Ask, p1, 5, 0, 0);
}
