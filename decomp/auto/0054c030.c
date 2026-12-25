#include "../types/movie.h"

/* registers the video and audio streams with the DirectShow interfaces */
GAME_FN(0x54c030, THISCALL, uint32_t, Movie_AddStreams, (Movie *self)) {
    uint32_t mm_stream = self->mm_stream;
    uint32_t vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x3c), mm_stream, GAME_VAR(uint32_t, 0x5f6d38), 0x5deb10, 0, 0);

    mm_stream = self->mm_stream;
    vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x3c), mm_stream, 0, 0x5deb00, 1, 0);

    mm_stream = self->mm_stream;
    vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x00), mm_stream, 0x5dea80, &self->stream);

    uint32_t stream = self->stream;
    vtbl = FIELD(uint32_t, stream, 0);
    return CALL_STD(FIELD(uint32_t, vtbl, 0x10), stream, 0x5deb10, &self->video);
}
