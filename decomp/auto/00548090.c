#include "../decomp.h"

/* Resets global state at Pad_DeviceVector, storing the high byte of this */
GAME_FN(0x548090, THISCALL, void, DeviceVector_ConstructGlobal, (void *self)) {
    Pad_DeviceVector = (uint8_t)((uintptr_t)self >> 24);
    Pad_Devices = 0;
    Pad_DevicesEnd = 0;
    GAME_VAR(uint32_t, 0xa3ee1c) = 0;
}
