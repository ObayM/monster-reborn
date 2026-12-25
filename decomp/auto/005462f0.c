#include "../decomp.h"

/* sets the object's vtable pointer, then tail-calls the base initializer at Picture_Release */
GAME_FN(0x5462f0, THISCALL, uint32_t, Picture_Destruct, (uint32_t *self))
{
    *self = STR(0x5dc8b4, "PcT");
    return CALL(Picture_Release, self);
}
