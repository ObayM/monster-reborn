#include "../types/movie.h"

/* Sets the mode byte, reporting 1 when it already had that value. */
GAME_FN(0x54c790, THISCALL, uint32_t, Movie_SetModeByte, (Movie *self, uint32_t value)) {
    uint8_t mode = (uint8_t)value;
    if (self->mode_byte == mode) {
        return 1;
    }
    self->mode_byte = mode;
    return 0;
}
