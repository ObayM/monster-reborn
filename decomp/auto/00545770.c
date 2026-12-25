#include "../decomp.h"

/* clears the field at offset 0x10 of the object */
GAME_FN(0x545770, THISCALL, void, Pace_ClearSlept, (int this))
{
    *(uint32_t *)(this + 0x10) = 0;
}
