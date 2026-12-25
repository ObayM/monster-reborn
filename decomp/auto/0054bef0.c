#include "../types/movie.h"

/* scalar deleting destructor: destroys the object, optionally frees it, returns this */
GAME_FN(0x54bef0, THISCALL, uint32_t, Movie_Delete, (Movie *self, uint32_t flags)) {
    CALL(Movie_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
