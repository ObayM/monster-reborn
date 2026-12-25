#include "../decomp.h"

/* closes the handle stored 0x38 bytes before this and clears its "open" flag */
GAME_FN(0x4934a0, THISCALL, uint32_t, Mp3File_Close, (void *self)) {
    if (FIELD(uint8_t, self, -0x38) == 0) {
        return 0;
    }
    uint32_t ok = WIN32(CloseHandle, FIELD(uint32_t, self, -0x34));
    FIELD(uint8_t, self, -0x38) = 0;
    return (ok & ~0xffu) | 1u;
}
