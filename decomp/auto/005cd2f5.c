#include "../decomp.h"

/* forwards two arguments and a constant data pointer to ExtFloat_Convert */
GAME_FN(0x5cd2f5, CDECLCALL, uint32_t, ExtFloat_ToFloat, (uint32_t param_1, uint32_t param_2)) {
    return CALL(ExtFloat_Convert, param_1, param_2, 0x5f1ff8);
}
