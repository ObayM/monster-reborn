#include "../types/movie.h"

/* Asks the stream for its state and reports whether it is the playing one. */
GAME_FN(0x54c760, THISCALL, uint32_t, Movie_IsPlaying, (Movie *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self; /* the original's push ecx */

    uint32_t stream = self->stream;
    if (stream == 0) {
        return 0;
    }

    uint32_t result = CALL_STD(*(uint32_t *)(*(uint32_t *)stream + 0x18), stream, (uint32_t)slot);
    return (result & 0xffffff00u) | (uint32_t)(*slot == 1);
}
