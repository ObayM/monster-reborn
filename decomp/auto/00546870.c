#include "../decomp.h"

/* frees the two LocalAlloc'd buffers at +0x28 and +0x2c and clears the pointers */
GAME_FN(0x546870, THISCALL, void, Picture_FreeBitmap, (void *self)) {
    if (FIELD(uint32_t, self, 0x28) != 0) {
        WIN32(LocalFree, FIELD(uint32_t, self, 0x28));
        FIELD(uint32_t, self, 0x28) = 0;
    }
    if (FIELD(uint32_t, self, 0x2c) != 0) {
        WIN32(LocalFree, FIELD(uint32_t, self, 0x2c));
        FIELD(uint32_t, self, 0x2c) = 0;
    }
}
