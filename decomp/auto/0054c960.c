#include "../types/movie.h"

/* returns the frame surface; when the sample reports 0x40003 the film ended and the movie updates itself */
GAME_FN(0x54c960, THISCALL, uint32_t, Movie_UpdateFrame, (Movie *self)) {
    if (self->ready == 0) {
        return 0;
    }

    if ((VCALL(self, MOVIE_IS_PLAYING) & 0xff) != 0) {
        uint32_t sample = self->sample;
        uint32_t sample_vtbl = *(uint32_t *)sample;
        uint32_t rc = CALL_THIS(*(uint32_t *)(sample_vtbl + 0x18), sample_vtbl, sample, 0, 0, 0, 0);
        if (rc == 0x40003) {
            VCALL(self, MOVIE_PLAY);
        }
    }

    return (uint32_t)&self->frame;
}
