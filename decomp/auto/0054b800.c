#include "../types/movie.h"

/* forwards the seek position to the player */
GAME_FN(0x54b800, THISCALL, uint32_t, MovieRef_Seek, (MovieRef *self, uint32_t position)) {
    return VCALL(self->player, MOVIE_SEEK, position);
}
