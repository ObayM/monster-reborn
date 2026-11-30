#include "../decomp.h"

/* thunk: forwards its single argument to 0x5b0b90 and passes its return value through */
GAME_FN(0x5b1310, CDECLCALL, uint32_t, sub_5b1310, (uint32_t a))
{
    return CALL_CDECL(0x5b0b90, a);
}
