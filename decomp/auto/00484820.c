#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x484820, THISCALL, void *, sub_484820, (void *self, uint32_t flags)) {
    CALL(sub_484e50, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
