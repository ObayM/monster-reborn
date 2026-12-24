#include "../decomp.h"

GAME_FN(0x40fb70, THISCALL, uint32_t, sub_40fb70, (uint32_t *self))
{
    *self = 0x5da5f4;
    return CALL_CDECL(0x494000, self);
}
