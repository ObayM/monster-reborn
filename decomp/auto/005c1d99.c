#include "../decomp.h"

/* out_of_range::_Doraise: throws a copy of itself */
GAME_FN(0x5c1d99, THISCALL, void, Raise_5c1d99, (const void *self)) {
    uint32_t error[7];
    CALL(Ctor_5c1dd2, error, self);
    CALL(CxxThrowException_5c4fb9, error, 0x5e90c0);
}
