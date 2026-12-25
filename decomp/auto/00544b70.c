#include "../decomp.h"

/* sets field at 0x3c of the object */
GAME_FN(0x544b70, THISCALL, void, Font_SetWeight, (uint32_t *self, uint32_t value))
{
    FIELD(uint32_t, self, 0x3c) = value;
}
