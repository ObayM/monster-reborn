#include "../types/movie.h"

/* registers the video and audio streams with the DirectShow interfaces */
GAME_FN(0x54c030, THISCALL, uint32_t, Movie_AddStreams, (Movie *self)) {
    uint32_t mm_stream = self->mm_stream;
    uint32_t vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x3c), mm_stream, Movie_MediaStreamObj, ADDR(Guid_IidDDrawMediaStream), 0, 0);

    mm_stream = self->mm_stream;
    vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x3c), mm_stream, 0, ADDR(Guid_IidDDrawStreamSample), 1, 0);

    mm_stream = self->mm_stream;
    vtbl = FIELD(uint32_t, mm_stream, 0);
    CALL_STD(FIELD(uint32_t, vtbl, 0x00), mm_stream, ADDR(Movie_IidIMultiMediaStream), &self->stream);

    uint32_t stream = self->stream;
    vtbl = FIELD(uint32_t, stream, 0);
    return CALL_STD(FIELD(uint32_t, vtbl, 0x10), stream, ADDR(Guid_IidDDrawMediaStream), &self->video);
}
