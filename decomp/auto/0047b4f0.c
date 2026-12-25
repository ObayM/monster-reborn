#include "../decomp.h"

/* static initializer, once */
GAME_FN(0x47b4f0, CDECLCALL, uint32_t, InitOnce_47b4f0, (void))
{
    if (!(GAME_VAR(uint8_t, StaticInit_Guard) & 1)) GAME_VAR(uint8_t, StaticInit_Guard) |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(sub_47b510);
}
