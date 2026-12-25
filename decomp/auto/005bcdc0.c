#include "../decomp.h"

GAME_FN(0x5bcdc0, CDECLCALL, uint32_t, Question_Discard, (uint32_t param_1, int32_t param_2, int32_t param_3, int32_t param_4)) {
    uint32_t flags;
    if (param_2 == 0) {
        return 0;
    }
    flags = 0;
    if (param_3 != 0) {
        flags = 1;
    }
    if (param_4 != 0) {
        flags |= 2;
    }
    return CALL(Question_Ask, param_1, 1, param_2, flags);
}
