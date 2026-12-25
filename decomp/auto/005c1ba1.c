#include "../types/exceptions.h"

/* logic_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1ba1, THISCALL, void, LogicError_ThrowCopy, (const LogicError *self)) {
    LogicError copy;
    CALL(LogicError_CopyConstruct, &copy, self);
    CALL(Crt_ThrowException, &copy, ADDR(LogicError_ThrowInfo));
}
