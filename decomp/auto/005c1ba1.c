#include "../decomp.h"

/* logic_error::_Doraise: throws a copy of itself */
GAME_FN(0x5c1ba1, THISCALL, void, Raise_5c1ba1, (const void *self)) {
    uint32_t error[7];
    CALL_THIS(0x5c1c17, error, self);
    CALL_STD(0x5c4fb9, error, 0x5e9008);
}
