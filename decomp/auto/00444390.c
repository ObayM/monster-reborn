#include "../decomp.h"

/* scalar deleting destructor: runs the destructor, frees the object when flag bit 0 is set, returns this */
GAME_FN(0x444390, THISCALL, uint32_t, Packet_Delete, (void *self, uint32_t flags)) {
    CALL(Packet_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
