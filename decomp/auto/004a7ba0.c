#include "../types/std.h"

/* the number of 16-byte entries between the first and end pointers, or 0 when the vector is empty */
GAME_FN(0x4a7ba0, THISCALL, int32_t, Vector_CountRectRefs, (Vector *self)) {
    if (self->first == NULL)
        return 0;
    return (int32_t)(self->end - self->first) >> 4;
}
