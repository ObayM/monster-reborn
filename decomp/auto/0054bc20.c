#include "../types/movie.h"

/* scalar deleting destructor: run destructor, free the object if flag bit 0 is set */
GAME_FN(0x54bc20, THISCALL, uint32_t, MovieStream_Delete, (MovieStream *self, uint32_t flags)) {
    CALL(MovieStream_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
