#include "../decomp.h"

/* returns the element count of a vector whose begin/end pointers are 8 bytes apart per element */
GAME_FN(0x477f40, THISCALL, int32_t, Vector8_GetCapacity, (void *self)) {
    uint32_t begin = FIELD(uint32_t, self, 0x04);
    if (begin == 0) {
        return 0;
    }
    return (int32_t)(FIELD(uint32_t, self, 0x0c) - begin) >> 3;
}
