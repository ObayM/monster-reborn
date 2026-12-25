#include "../decomp.h"

GAME_FN(0x566cd0, THISCALL, void, Window_SetSize, (void *self, int32_t a, int32_t b)) {
    if (FIELD(int32_t, self, 0x30) != a || FIELD(int32_t, self, 0x34) != b) {
        FIELD(int32_t, self, 0x30) = a;
        FIELD(int32_t, self, 0x34) = b;
        FIELD(uint8_t, self, 0x67) = 1;
    }
}
