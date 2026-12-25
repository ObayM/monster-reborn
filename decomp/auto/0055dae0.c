#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x55dae0, CDECLCALL, uint32_t, ByteBuffer_StaticInit2, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag = (uint8_t)(*flag | 1);
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
