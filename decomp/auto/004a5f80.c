#include "../decomp.h"

/* one-time initialization flag and registration of a callback */
GAME_FN(0x4a5f80, CDECLCALL, uint32_t, FileFinder_StaticInit2, (void)) {
    if ((StaticInit_Guard & 1) == 0) {
        StaticInit_Guard |= 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
