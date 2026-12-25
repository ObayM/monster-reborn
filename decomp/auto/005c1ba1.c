#include "../decomp.h"

/* logic_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1ba1, THISCALL, void, Raise_5c1ba1, (const void *self)) {
    uint32_t error[7];
    CALL(Ctor_5c1c17, error, self);
    CALL(CxxThrowException_5c4fb9, error, 0x5e9008);
}
