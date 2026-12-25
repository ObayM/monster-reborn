#include "../decomp.h"

GAME_FN(0x5bcee0, CDECLCALL, uint32_t, Question_HandCard, (uint32_t param_1, uint32_t param_2)) {
    return CALL(Question_Ask, param_1, 6, param_2, 0);
}
