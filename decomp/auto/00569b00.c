#include "../decomp.h"

GAME_FN(0x569b00, CDECLCALL, int32_t, Field_CountFaceUpBoth, (uint32_t arg)) {
    int32_t a = (int32_t)CALL(Field_CountFaceUpExcept, 1, arg, 0xffffffff);
    int32_t b = (int32_t)CALL(Field_CountFaceUpExcept, 0, arg, 0xffffffff);
    return b + a;
}
