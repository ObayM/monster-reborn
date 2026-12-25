#include "../types/movie.h"

/* remembers where the frame gets drawn */
GAME_FN(0x54c940, THISCALL, uint32_t, Movie_SetPosition, (Movie *self, uint32_t x, uint32_t y)) {
    self->x = x;
    self->y = y;
    return x;
}
