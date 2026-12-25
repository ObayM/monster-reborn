#include "../decomp.h"

/* reads up to the requested bytes, clamped to the tracked remaining count, and updates it */
GAME_FN(0x493540, THISCALL, uint32_t, Mp3File_Read, (uint8_t *self, void *buffer, uint32_t requested))
{
    uint32_t remaining = FIELD(uint32_t, self, -0x10);
    uint32_t count = (remaining < requested) ? remaining : requested;

    if (WIN32(ReadFile, FIELD(uint32_t, self, -0x34), buffer, count, &requested, 0) == 0) {
        (void)WIN32(GetLastError);
        return 0;
    }
    uint32_t got = requested;
    FIELD(uint32_t, self, -0x10) = FIELD(uint32_t, self, -0x10) - got;
    return got;
}
