#include "../types/movie.h"

/* returns the address of the movie's field at 0x120 */
GAME_FN(0x54be60, THISCALL, uint32_t, Movie_GetDrawPos, (Movie *self)) {
    return (uint32_t)&self->active;
}
