#include "../types/movie.h"

/* returns the frame surface; when the sample reports 0x40003 the film ended and the movie updates itself */
GAME_FN(0x54c960, THISCALL, uint32_t, Movie_UpdateFrame, (Movie *self)) {
    if (self->ready == 0) {
        return 0;
    }

    uint32_t vtbl = *(uint32_t *)self;
    uint32_t r = CALL_THIS(*(uint32_t *)(vtbl + 0x1c), self);
    if ((r & 0xff) != 0) {
        uint32_t sample = self->sample;
        uint32_t sample_vtbl = *(uint32_t *)sample;
        uint32_t rc = CALL_THIS(*(uint32_t *)(sample_vtbl + 0x18), sample_vtbl, sample, 0, 0, 0, 0);
        if (rc == 0x40003) {
            uint32_t movie_vtbl = *(uint32_t *)self;
            CALL_THIS(*(uint32_t *)(movie_vtbl + 0x14), self);
        }
    }

    return (uint32_t)&self->frame;
}
