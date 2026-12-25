#include "../decomp.h"

/* lazily initializes a global flag and registers a callback with the subsystem at Exit_Register */
GAME_FN(0x494850, CDECLCALL, uint32_t, MusicPlayer_StaticInit2, (void)) {
    uint8_t cl = StaticInit_Guard;
    if ((cl & 1) == 0) {
        cl |= 1;
        StaticInit_Guard = cl;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
