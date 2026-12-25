#include "../decomp.h"

/* scalar deleting destructor: calls destructor at ResultScreen_Destruct and frees self if bit 0 is set */
GAME_FN(0x484980, THISCALL, void *, ResultScreen_Delete, (void *self, uint32_t flags)) {
    CALL(ResultScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
