#include "../decomp.h"

/* first node of a list, through the out pointer */
GAME_FN(0x4128d0, THISCALL, uint32_t *, FirstNode_4128d0, (uint8_t *self, uint32_t *out))
{
    *out = *(uint32_t *)FIELD(uint32_t, self, 4);
    return out;
}
