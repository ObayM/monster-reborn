#include "../decomp.h"

/* forwards one argument to a thiscall method on a global object at 0x5f3280 + 0x1328 */
GAME_FN(0x44bad0, CDECLCALL, void, sub_44bad0, (uint32_t param))
{
    void *self = (void *)(GAME_VAR(uint32_t, 0x5f3280) + 0x1328);
    CALL_THIS(0x448c50, self, param);
}
