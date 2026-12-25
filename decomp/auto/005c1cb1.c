#include "../decomp.h"

/* length_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1cb1, THISCALL, void, LengthError_Raise, (const void *self)) {
    uint32_t error[7];
    CALL(LengthError_CopyConstruct, error, self);
    CALL(Crt_ThrowException, error, ADDR(LengthError_ThrowInfo));
}
