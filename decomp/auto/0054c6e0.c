#include "../types/movie.h"

/* Starts playback: remembers the current time and sets the stream playing. */
GAME_FN(0x54c6e0, THISCALL, int32_t, Movie_Play, (Movie *self)) {
    if (self->stream == 0) {
        return -1;
    }

    int32_t count = (int32_t)self->play_count;
    self->play_count += (count > 0) - (count < 0);

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[7], self) == 0) {
        return -1;
    }

    self->play_count = 1;

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[8], stream, &self->saved_time[0]);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 0);

    return 0;
}
