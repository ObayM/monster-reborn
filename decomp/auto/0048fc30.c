#include "../types/music.h"

/* clears the four fields from 0x10 on */
GAME_FN(0x48fc30, THISCALL, uint32_t, StreamBuffer_ClearState, (StreamBuffer *self)) {
    self->pending = 0;
    self->offset = 0;
    self->unknown_18 = 0;
    self->size = 0;
    return 1;
}
