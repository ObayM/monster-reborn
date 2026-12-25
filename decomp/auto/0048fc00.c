#include "../types/music.h"

/* sets the object's vtable pointer to StreamBuffer_BaseVtable */
GAME_FN(0x48fc00, THISCALL, void, StreamBuffer_ConstructBase, (StreamBuffer *self)) {
    self->vtbl = ADDR(StreamBuffer_BaseVtable);
}
