#include "../types/music.h"

/* returns the buffer's size in bytes */
GAME_FN(0x48fc50, THISCALL, uint32_t, StreamBuffer_GetSize, (StreamBuffer *self)) {
    return self->size;
}
