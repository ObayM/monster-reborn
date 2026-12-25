#include "../types/movie.h"

/* Stops the stream, rewinds it to the start and clears the play count. */
GAME_FN(0x54c610, THISCALL, int32_t, Movie_Stop, (Movie *self)) {
    if (self->stream == 0) {
        return -1;
    }

    uint32_t *vtbl = (uint32_t *)self->vtbl;
    CALL_THIS(vtbl[5], self);

    uint32_t stream = self->stream;
    uint32_t *stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[10], stream, 0, 0);

    stream = self->stream;
    stream_vtbl = *(uint32_t **)stream;
    CALL_STD(stream_vtbl[7], stream, 1);

    self->play_count = 0;
    return 0;
}
