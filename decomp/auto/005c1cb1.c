#include "../decomp.h"

/* length_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1cb1, THISCALL, void, Raise_5c1cb1, (const void *self)) {
    uint32_t error[7];
    CALL(sub_5c1cea, error, self);
    CALL(CxxThrowException_5c4fb9, error, 0x5e8f98);
}
