#include "../decomp.h"

/* logic_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1ba1, THISCALL, void, LogicError_ThrowCopy, (const void *self)) {
    uint32_t error[7];
    CALL(LogicError_CopyConstruct, error, self);
    CALL(Crt_ThrowException, error, 0x5e9008);
}
