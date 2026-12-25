#include "../types/music.h"

GAME_FN(0x48fec0, THISCALL, uint32_t, StreamBuffer_GetOffset, (StreamBuffer *self)) {
    return self->offset;
}
