#include "../types/movie.h"

/* method 0x30 of the object at 0x1a8 */
GAME_FN(0x54c010, THISCALL, uint32_t, Movie_InitStream, (Movie *self)) {
    uint32_t *stream = (uint32_t *)self->mm_stream;
    return CALL_STD(FIELD(uint32_t, *stream, 0x30), stream, 0, 0, 0);
}
