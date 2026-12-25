#include "../decomp.h"

/* Moves this back from the hook base and deletes the movie. */
GAME_FN(0x54d3b0, THISCALL, uint32_t, Movie_DeleteFromHook, (uint32_t self, uint32_t flags)) {
    return CALL(Movie_Delete, self - 4, flags);
}
