#include "../decomp.h"

GAME_FN(0x5bcfa0, CDECLCALL, uint32_t, Question_MonsterType, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Question_Ask, param_1, 9, param_2, 0);
}
