#include "../types/movie.h"

/* forwards both arguments to the player's SetPosition method */
GAME_FN(0x54b850, THISCALL, uint32_t, MovieRef_SetPosition, (MovieRef *self, uint32_t a, uint32_t b)) {
    return VCALL(self->player, MOVIE_SET_POSITION, a, b);
}
