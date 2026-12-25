#include "../decomp.h"

/* stores a value at +0x6c, resolves it via Color_ConvertToPixelFormat into +0x70, returns 1 if lookup failed, -1 if +4 is null */
GAME_FN(0x4ac1b0, THISCALL, uint32_t, sub_4ac1b0, (void *self, uint32_t arg)) {
    if (FIELD(uint32_t, self, 0x4) == 0) {
        return 0xffffffff;
    }
    FIELD(uint32_t, self, 0x6c) = arg;
    uint32_t r = CALL(Color_ConvertToPixelFormat, self, arg);
    FIELD(uint32_t, self, 0x70) = r;
    return r == 0xffffffff;
}
