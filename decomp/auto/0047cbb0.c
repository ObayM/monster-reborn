#include "../decomp.h"

/* sets a one-time initialization flag and registers a callback */
GAME_FN(0x47cbb0, CDECLCALL, uint32_t, AlbumCardInfo_StaticInit, (void)) {
    uint8_t *flag = &StaticInit_Guard;
    if ((*flag & 1) == 0) {
        *flag |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
