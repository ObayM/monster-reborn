#include "../decomp.h"

/* scalar deleting destructor: run the destructor, free the object if the flag asks for it */
GAME_FN(0x41c430, THISCALL, uint32_t, DuelDetail_Delete, (uint32_t self, uint32_t flags)) {
    CALL(DuelDetail_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
