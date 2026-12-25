#include "../types/movie.h"

/* forwards to the movie's Movie_HasAudio */
GAME_FN(0x54b8a0, THISCALL, uint32_t, MovieRef_HasAudio, (MovieRef *self)) {
    return VCALL(self->player, MOVIE_HAS_AUDIO);
}
