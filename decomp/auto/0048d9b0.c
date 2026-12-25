#include "../decomp.h"

/* calls the object's reset/init helper, then optionally frees it when flag bit 0 is set */
GAME_FN(0x48d9b0, THISCALL, uint32_t, Chat_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Chat_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
