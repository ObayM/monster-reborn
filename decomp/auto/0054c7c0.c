#include "../types/movie.h"

/* Returns the stream's 64-bit time divided by 10000, or -1 without a stream. */
GAME_FN(0x54c7c0, THISCALL, uint32_t, Movie_GetPosition, (Movie *self)) {
    uint32_t stream = self->stream;
    if (stream == 0) {
        return 0xffffffff;
    }

    uint32_t vtable = *(uint32_t *)stream;
    uint32_t *time = (uint32_t *)guest_frame();
    CALL_STD(*(uint32_t *)(vtable + 0x20), stream, (uint32_t)time);
    return CALL(Crt_DivideI64, time[0], time[1], 10000, 0);
}
