#include "../decomp.h"

/* forwards an address to a registration routine (e.g. atexit-style) */
GAME_FN(0x5480b0, CDECLCALL, uint32_t, DeviceVector_AtExit, (void)) {
    return CALL(Exit_Register, AT_DeviceVector_StaticDestruct);
}
