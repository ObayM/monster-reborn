#include "../types/movie.h"

/* forwards both arguments to the player's GetDuration method */
GAME_FN(0x54b830, THISCALL, uint32_t, MovieRef_GetDuration, (MovieRef *self, uint32_t a, uint32_t b)) {
    return VCALL(self->player, MOVIE_GET_DURATION, a, b);
}
