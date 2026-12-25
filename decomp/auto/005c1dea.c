#include "../decomp.h"

/* runs the two static constructors */
GAME_FN(0x5c1dea, CDECLCALL, uint32_t, Crt_InitStatics, (void))
{
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    CALL(Crt_RegisterStaticCallback);
    if (!(StaticInit_Guard2 & 1)) StaticInit_Guard2 |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Crt_RegisterStaticObject);
}
