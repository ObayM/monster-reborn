#include "../decomp.h"

/* registers the cleanup of the global device list */
GAME_FN(0x5480b0, CDECLCALL, uint32_t, DeviceVector_AtExit, (void)) {
    return CALL(Exit_Register, AT_DeviceVector_StaticDestruct);
}
