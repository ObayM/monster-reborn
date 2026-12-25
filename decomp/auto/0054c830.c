#include "../types/movie.h"

/* sets the movie's volume through its audio interface, and remembers it when that worked */
GAME_FN(0x54c830, THISCALL, int32_t, Movie_SetVolume, (Movie *self, uint32_t volume)) {
    uint32_t audio = self->audio;
    if (audio == 0) {
        return -1;
    }
    uint32_t vtbl = *(uint32_t *)audio;
    int32_t result = (int32_t)CALL_THIS(*(uint32_t *)(vtbl + 0x1c), vtbl, audio, volume);
    if (result == 0) {
        self->volume = volume;
    }
    return result;
}
