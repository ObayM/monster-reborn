#include "../decomp.h"

/* which of the two are set now and weren't before */
GAME_FN(0x54b1d0, THISCALL, uint32_t, GetEdges_54b1d0, (uint8_t *self, uint8_t *a, uint8_t *b))
{
    *b = !self[6] && self[0xc];
    return *a = !self[7] && self[0xd];
}
