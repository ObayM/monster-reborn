#include "../decomp.h"

GAME_FN(0x5be160, CDECLCALL, uint32_t, Save_Reset, (void))
{
    CALL(MemZero, &Save_Data, 0x1188);
    GAME_VAR(uint16_t, 0xa53cc8) = 0x10;
    Save_Volume = 0xff;
    guest_shift(4);   /* a jmp */
    return CALL(Save_SetDefaultName);
}
