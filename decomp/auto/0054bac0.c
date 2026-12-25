#include "../decomp.h"

/* always refuses */
GAME_FN(0x54bac0, THISCALL, uint32_t, NoMovie_Refuse, (uint8_t *self, uint32_t))
{
    return 0xffffffff;
}
