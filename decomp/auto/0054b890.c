#include "../types/movie.h"

/* tail-forwards to the movie's Movie_IsOpen, keeping the caller's EDX */
GAME_FN(0x54b890, FASTCALL, uint32_t, MovieRef_IsOpen, (MovieRef *self, uint32_t edx)) {
    uint32_t *vtbl = *(uint32_t **)self->player;
    return CALL_FAST(vtbl[MOVIE_IS_OPEN / 4], self->player, edx);
}
