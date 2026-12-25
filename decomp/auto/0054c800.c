#include "../types/movie.h"

/* Reads the volume from the audio control, or -1 without one. */
GAME_FN(0x54c800, THISCALL, uint32_t, Movie_GetVolume, (Movie *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self; /* the original's push ecx */

    uint32_t audio = self->audio;
    if (audio == 0) {
        return 0xffffffff;
    }

    CALL_STD(*(uint32_t *)(*(uint32_t *)audio + 0x20), audio, (uint32_t)slot);
    return *slot;
}
