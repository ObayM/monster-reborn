#include "../types/movie.h"

/* scalar deleting destructor: runs destruction and optionally frees the object */
GAME_FN(0x54b8f0, THISCALL, void *, MovieRef_Delete, (MovieRef *self, uint32_t flags)) {
    CALL(MovieRef_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
