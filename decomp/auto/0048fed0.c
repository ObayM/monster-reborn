#include "../types/music.h"

/* Clears the fill state, then forwards the argument to a virtual method of the reader. */
GAME_FN(0x48fed0, THISCALL, uint32_t, StreamBuffer_Rewind, (StreamBuffer *self, uint32_t arg)) {
    self->pending = 0;
    self->offset = 0;
    self->unknown_18 = 0;

    void *reader = (void *)self->reader;
    return VCALL(reader, 0x18, arg);
}
