#include "../types/std.h"

/* returns the element count of a vector whose begin/end pointers are 8 bytes apart per element */
GAME_FN(0x477f40, THISCALL, int32_t, Vector8_GetCapacity, (Vector *self)) {
    if (self->first == NULL) {
        return 0;
    }
    return (int32_t)(self->end - self->first) >> 3;
}
