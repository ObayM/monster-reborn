#include "../types/movie.h"

/* the stream's vtable, the slots this file calls. 0x18 reads the play state,
 * 0x1c sets it, 0x20 reads the current position and 0x28 moves to one */
typedef struct StreamVtable {
    uint32_t unknown_00[6];     /* 0x00 */
    uint32_t get_state;         /* 0x18 */
    uint32_t set_state;         /* 0x1c */
    uint32_t get_time;          /* 0x20 */
    uint32_t unknown_24;        /* 0x24 */
    uint32_t seek;              /* 0x28 */
} StreamVtable;

/* the stream interface: a vtable pointer */
typedef struct Stream {
    StreamVtable *vtable;
} Stream;

/* the movie's stream, or NULL when the movie is closed */
static Stream *movie_stream(Movie *self) {
    return (Stream *)(uintptr_t)self->stream;
}

/* seeks to position * 10000 on the stream, stopping it first and returning it to its old state */
GAME_FN(0x54c860, THISCALL, uint32_t, Movie_Seek, (Movie *self, int32_t position))
{
    Stream *stream = movie_stream(self);
    uint32_t state, current_time[2];

    if (stream == NULL) {
        return 0xffffffff;
    }

    CALL_STD(stream->vtable->get_state, stream, &state);

    stream = movie_stream(self);
    CALL_STD(stream->vtable->get_time, stream, current_time);

    stream = movie_stream(self);
    CALL_STD(stream->vtable->set_state, stream, 0u);

    stream = movie_stream(self);
    StreamVtable *vtable = stream->vtable;

    uint64_t units = GCALL_(guest_call64, CONV_STD, AT_Crt_Multiply64, position, position >> 31, 10000, 0);
    CALL_STD(vtable->seek, stream, (uint32_t)units, (uint32_t)(units >> 32));

    stream = movie_stream(self);
    CALL_STD(stream->vtable->get_time, stream, self->saved_time);

    stream = movie_stream(self);
    return CALL_STD(stream->vtable->set_state, stream, state);
}
