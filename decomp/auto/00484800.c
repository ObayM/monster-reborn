#include "../types/screen.h"

/* scalar deleting destructor */
GAME_FN(0x484800, THISCALL, uint32_t, MovieScreen_Delete, (MovieScreen *self, uint32_t flags)) {
    CALL(MovieScreen_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
