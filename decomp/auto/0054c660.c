#include "../types/movie.h"

/* Counts the play down; at zero it restores the saved time and stops the stream. */
GAME_FN(0x54c660, THISCALL, uint32_t, Movie_Pause, (Movie *self)) {
    if (self->stream == 0) {
        return 0xffffffff;
    }

    uint32_t count = self->play_count;
    if (count == 0) {
        return 0;
    }
    count--;
    self->play_count = count;
    if (count != 0) {
        return 0;
    }

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    if ((uint8_t)CALL_THIS(vtbl[7], self) != 0) {
        return 0;
    }

    uint32_t time_low = self->saved_time[0];
    uint32_t time_high = self->saved_time[1];

    vtbl = (uint32_t *)self->vtbl;
    CALL_THIS(vtbl[5], self);

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[10], stream, time_low, time_high);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 1);

    self->play_count = 0;
    return 0;
}
