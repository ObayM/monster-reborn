#include "../decomp.h"

GAME_FN(0x5cd2df, CDECLCALL, uint32_t, ExtFloat_ToDouble, (uint32_t param_1, uint32_t param_2)) {
    return CALL(ExtFloat_Convert, param_1, param_2, 0x5f1fe0);
}
