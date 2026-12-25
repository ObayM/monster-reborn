#include "../decomp.h"

GAME_FN(0x566cd0, THISCALL, void, Window_SetSize, (void *self, int32_t width, int32_t height)) {
    if (FIELD(int32_t, self, 0x30) != width || FIELD(int32_t, self, 0x34) != height) {
        FIELD(int32_t, self, 0x30) = width;
        FIELD(int32_t, self, 0x34) = height;
        FIELD(uint8_t, self, 0x67) = 1;
    }
}
