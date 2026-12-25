#include "../types/movie.h"

/* reads a slot of a COM object's vtable */
static uint32_t Com_Slot(uint32_t com, uint32_t slot_offset) {
    return FIELD(uint32_t, FIELD(uint32_t, (void *)(uintptr_t)com, 0), slot_offset);
}

/* registers the video and audio streams with the DirectShow interfaces */
GAME_FN(0x54c030, THISCALL, uint32_t, Movie_AddStreams, (Movie *self)) {
    uint32_t mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0x3c), mm_stream, Movie_MediaStreamObj, ADDR(Guid_IidDDrawMediaStream), 0, 0);

    mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0x3c), mm_stream, 0, ADDR(Guid_IidDDrawStreamSample), 1, 0);

    mm_stream = self->mm_stream;
    CALL_STD(Com_Slot(mm_stream, 0), mm_stream, ADDR(Movie_IidIMultiMediaStream), &self->stream);

    uint32_t stream = self->stream;
    return CALL_STD(Com_Slot(stream, 0x10), stream, ADDR(Guid_IidDDrawMediaStream), &self->video);
}
