#include "../types/movie.h"

/* forwards the volume to the player */
GAME_FN(0x54b810, THISCALL, uint32_t, MovieRef_SetVolume, (MovieRef *self, uint32_t volume)) {
    return VCALL(self->player, MOVIE_SET_VOLUME, volume);
}
