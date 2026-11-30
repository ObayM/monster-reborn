#include "../decomp.h"

/* element count of a vector: (end - begin) / 4, 0 when unallocated */
GAME_FN(0x44ee10, THISCALL, int32_t, Vector_Size_44ee10, (uint8_t *self)) {
    int32_t begin = FIELD(int32_t, self, 4);
    if (begin == 0) {
        return 0;
    }
    return (FIELD(int32_t, self, 8) - begin) >> 2;
}
