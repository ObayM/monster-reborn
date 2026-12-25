#include "../types/std.h"

/* copies a vector's allocator byte and leaves the array itself empty */
GAME_FN(0x486050, THISCALL, void, Vector_ConstructWithAlloc, (Vector *self, Vector *src)) {
    self->alloc = src->alloc;
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}
