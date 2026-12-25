#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the memory when asked */
GAME_FN(0x48fef0, THISCALL, uint32_t, StreamBuffer_Delete, (uint32_t self, uint32_t flags)) {
    CALL(StreamBuffer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
