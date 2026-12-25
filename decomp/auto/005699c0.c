#include "../decomp.h"

GAME_FN(0x5699c0, CDECLCALL, int32_t, Field_CountActiveBoth, (uint32_t param_1)) {
    int32_t a = (int32_t)CALL(Field_CountActiveExcept, 1, param_1, 0xffffffff);
    int32_t b = (int32_t)CALL(Field_CountActiveExcept, 0, param_1, 0xffffffff);
    return b + a;
}
