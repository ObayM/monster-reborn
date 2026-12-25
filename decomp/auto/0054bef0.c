#include "../decomp.h"

/* scalar deleting destructor: destroys the object, optionally frees it, returns this */
GAME_FN(0x54bef0, THISCALL, uint32_t, Movie_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Movie_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
