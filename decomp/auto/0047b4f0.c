#include "../decomp.h"

/* static initializer, once */
GAME_FN(0x47b4f0, CDECLCALL, uint32_t, Language_StaticInit, (void))
{
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Language_RegisterExit);
}
