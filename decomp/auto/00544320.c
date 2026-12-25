#include "../types/std.h"

/* number of 16-byte elements between the vector's first and last pointers, 0 when empty */
GAME_FN(0x544320, THISCALL, int32_t, Vector_CountRefs, (Vector *self))
{
    uint8_t *begin = self->first;
    if (begin == NULL) {
        return 0;
    }
    return (int32_t)(self->last - begin) >> 4;
}
