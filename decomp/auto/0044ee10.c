#include "../types/std.h"

/* element count of a vector: (last - first) / 4, 0 when unallocated */
GAME_FN(0x44ee10, THISCALL, int32_t, Vector_Size, (Vector *self)) {
    uint8_t *first = self->first;
    if (first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - first) >> 2;
}
