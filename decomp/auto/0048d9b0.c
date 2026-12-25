#include "../decomp.h"

/* lets go of the object, freeing its memory when bit 0 of flags is set */
GAME_FN(0x48d9b0, THISCALL, uint32_t, Chat_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Chat_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}
