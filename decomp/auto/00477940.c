#include "../decomp.h"

/* returns the number of 8-byte elements in a vector, or 0 if its data pointer is null */
GAME_FN(0x477940, THISCALL, int32_t, Vector8_GetCount_477940, (void *self)) {
    int32_t begin = FIELD(int32_t, self, 0x4);
    if (begin == 0) {
        return 0;
    }
    return (FIELD(int32_t, self, 0x8) - begin) >> 3;
}
