#include "../types/movie.h"

/* releases a COM object held in a field and clears the field */
static void Com_LetGo(uint32_t *field) {
    uint32_t com = *field;
    if (com != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, com, 0), 8), com);
        *field = 0;
    }
}

/* stops the movie, resets its flags and releases up to five owned sub-objects */
GAME_FN(0x54c560, THISCALL, uint32_t, Movie_Close, (Movie *self)) {
    VCALL(self, MOVIE_PLAY);

    uint8_t *active_flag = (uint8_t *)VCALL(self, 0x48);
    *active_flag = 0;

    uint32_t sample = self->sample;
    self->opened = 0;
    self->ready = 0;
    self->has_audio = 0;

    if (sample != 0)
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, sample, 0), 0x1c), sample, 7, 0xffffffff);

    Com_LetGo(&self->sample);
    Com_LetGo(&self->ddraw_video);
    Com_LetGo(&self->audio);
    Com_LetGo(&self->video);
    Com_LetGo(&self->stream);

    return 0;
}
