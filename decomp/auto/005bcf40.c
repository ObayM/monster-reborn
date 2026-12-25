#include "../decomp.h"

GAME_FN(0x5bcf40, CDECLCALL, uint32_t, Question_YesNo, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Question_Ask, param_1, 0xd, param_2, 0);
}
