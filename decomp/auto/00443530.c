#include "../decomp.h"

/* scalar deleting destructor: run the destructor body, then free the object if the delete flag bit is set */
GAME_FN(0x443530, THISCALL, uint32_t, NetPeer_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(NetPeer_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
