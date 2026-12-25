#include "../types/std.h"

/* Frees the buffer and empties the vector. */
GAME_FN(0x45b9f0, THISCALL, void, Vector_Free, (Vector *self)) {
    CALL(Mem_Free, self->first);
    self->first = NULL;
    self->last = NULL;
    self->end = NULL;
}
