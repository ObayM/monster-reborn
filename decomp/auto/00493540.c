#include "../decomp.h"

/* reads up to the requested bytes, clamped to the tracked remaining count, and updates it */
GAME_FN(0x493540, THISCALL, uint32_t, Stream_Read_493540, (uint8_t *self, void *buffer, uint32_t requested))
{
    uint32_t avail = FIELD(uint32_t, self, -0x10);
    uint32_t n = (avail < requested) ? avail : requested;
    uint32_t handle = FIELD(uint32_t, self, -0x34);

    if (CALL_STD(GAME_VAR(uint32_t, 0x5da198), handle, buffer, n, &requested, 0) == 0) {
        (void)CALL_STD(GAME_VAR(uint32_t, 0x5da1b0));
        return 0;
    }
    {
        uint32_t got = requested;
        FIELD(uint32_t, self, -0x10) = FIELD(uint32_t, self, -0x10) - got;
        return got;
    }
}
