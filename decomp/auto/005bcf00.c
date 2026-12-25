#include "../decomp.h"

GAME_FN(0x5bcf00, CDECLCALL, uint32_t, Question_Tribute, (uint32_t param_1, uint32_t param_2, uint32_t param_3)) {
    return CALL(Question_Ask, param_1, 8, param_2, param_3);
}
