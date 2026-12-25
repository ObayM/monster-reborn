#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x55dae0, CDECLCALL, uint32_t, ByteBuffer_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0)
        StaticInit_Guard |= 1;
    return CALL(Exit_Register, AT_Static_DoNothing);
}
