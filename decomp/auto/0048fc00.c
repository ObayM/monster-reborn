#include "../decomp.h"

/* sets the object's vtable pointer to StreamBuffer_BaseVtable */
GAME_FN(0x48fc00, THISCALL, void, StreamBuffer_ConstructBase, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(StreamBuffer_BaseVtable);
}
