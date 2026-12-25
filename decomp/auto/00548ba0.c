#include "../decomp.h"

/* returns the number of 0x14-byte elements between the begin and end pointers */
GAME_FN(0x548ba0, THISCALL, int32_t, DeviceVector_Count, (void *self)) {
    uint32_t begin = FIELD(uint32_t, self, 0x4);
    if (begin == 0) {
        return 0;
    }
    uint32_t end = FIELD(uint32_t, self, 0x8);
    int32_t diff = (int32_t)(end - begin);
    return diff / 0x14;
}
