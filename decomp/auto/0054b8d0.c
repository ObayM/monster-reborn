#include "../types/movie.h"

/* forwards three arguments to Movie_SetSize */
GAME_FN(0x54b8d0, THISCALL, uint32_t, MovieRef_SetSize,
        (MovieRef *self, uint32_t a, uint32_t b, uint32_t c)) {
    return VCALL(self->player, MOVIE_SET_SIZE, a, b, c);
}
