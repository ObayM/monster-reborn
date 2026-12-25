#include "../types/movie.h"

/* returns the address of the movie's field at 0x18d */
GAME_FN(0x54be80, THISCALL, uint32_t, Movie_GetCenterFlag, (Movie *self)) {
    return (uint32_t)&self->center;
}
