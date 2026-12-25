#include "../types/std.h"

/* returns the number of 8-byte elements in a vector, or 0 if its data pointer is null */
GAME_FN(0x477940, THISCALL, int32_t, Vector8_GetCount, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->last - self->first) >> 3;
}
