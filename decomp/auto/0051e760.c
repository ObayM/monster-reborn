#include "../decomp.h"

/* registers a shutdown callback exactly once via a static guard flag */
GAME_FN(0x51e760, CDECLCALL, uint32_t, Polygon_StaticInit, (void))
{
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
