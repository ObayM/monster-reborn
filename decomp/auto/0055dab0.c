#include "../decomp.h"

/* sets a one-time init flag, then registers a callback */
GAME_FN(0x55dab0, CDECLCALL, uint32_t, ByteBuffer_StaticInit1, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
