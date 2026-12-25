#include "../types/std.h"

/* number of elements in a pointer array: (end - begin) / 4, or 0 when empty */
GAME_FN(0x45bb00, THISCALL, int32_t, Vector_Capacity, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->end - self->first) >> 2;
}
