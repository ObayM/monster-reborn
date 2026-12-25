#include "../decomp.h"

/* one-time cleanup guarded by a flag; clears a global object and its related fields */
GAME_FN(0x5480c0, CDECLCALL, void, DeviceVector_StaticDestruct, (void)) {
    uint8_t flags = GAME_VAR(uint8_t, 0xa3ee08);
    if ((flags & 1) == 0) {
        uint32_t value = Pad_Devices;
        GAME_VAR(uint8_t, 0xa3ee08) = (uint8_t)(flags | 1);
        CALL(Mem_Free, value);
        Pad_Devices = 0;
        Pad_DevicesEnd = 0;
        GAME_VAR(uint32_t, 0xa3ee1c) = 0;
    }
}
