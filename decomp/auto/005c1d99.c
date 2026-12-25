#include "../decomp.h"

/* out_of_range::_Doraise: throws a copy of itself */
GAME_FN(0x5c1d99, THISCALL, void, OutOfRange_Raise, (const void *self)) {
    uint32_t error[7];
    CALL(OutOfRange_CopyConstruct, error, self);
    CALL(Crt_ThrowException, error, ADDR(OutOfRange_ThrowInfo));
}
