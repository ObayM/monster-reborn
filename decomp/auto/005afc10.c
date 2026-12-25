#include "../decomp.h"

GAME_FN(0x5afc10, CDECLCALL, uint32_t, Selection_IsTaken, (uint32_t param_1)) {
    int32_t r = (int32_t)CALL(Selection_GetNumber, param_1);
    return (uint32_t)(0 < r);
}
