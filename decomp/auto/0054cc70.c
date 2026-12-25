#include "../types/movie.h"
#include "../pictures.h"

/* returns the embedded sub-object at this+0x114 (or NULL if inactive), refreshing its contents first */
GAME_FN(0x54cc70, THISCALL, uint32_t *, Movie_GetFrameSurface, (Movie *self)) {
    if (!self->ready) return NULL;
    if ((uint8_t)VCALL(self, MOVIE_IS_PLAYING)) {
        uint32_t sample = self->sample;
        uint32_t res = CALL_THIS(VIRTUAL(sample, 0x18), *(uint32_t *)sample, sample, 0, 0, 0, 0);
        if (res == 0x40003) {
            VCALL(self, MOVIE_PLAY);
            return (uint32_t *)self->unknown_114;
        }
        CALL(Surface_CopyTo32Bit, &self->frame, self->unknown_114, 0, 0, 0, 0, 0);
    }
    return (uint32_t *)self->unknown_114;
}
