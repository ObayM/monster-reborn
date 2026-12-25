#include "../decomp.h"

/* frees the device list once, guarded by bit 0 of the shared init flag */
GAME_FN(0x5480c0, CDECLCALL, void, DeviceVector_StaticDestruct, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa3ee08);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0xa3ee08) = (uint8_t)(flags | 1);
        CALL(Mem_Free, Pad_Devices);
        Pad_Devices = 0;
        Pad_DevicesEnd = 0;
        GAME_VAR(uint32_t, 0xa3ee1c) = 0;
    }
}
