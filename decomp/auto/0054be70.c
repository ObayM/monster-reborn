#include "../types/movie.h"

/* returns the address of the movie's field at 0x12e */
GAME_FN(0x54be70, THISCALL, uint32_t, Movie_GetField12E, (Movie *self)) {
    return (uint32_t)self->unknown_12e;
}
