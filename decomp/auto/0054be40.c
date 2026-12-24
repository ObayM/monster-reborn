#include "../decomp.h"

/* the same as its method 0x14 */
GAME_FN(0x54be40, THISCALL, uint32_t, Method5_54be40, (uint32_t *self))
{
    guest_shift(4);   /* a jmp */
    return CALL_THIS(FIELD(uint32_t, *self, 0x14), self);
}
