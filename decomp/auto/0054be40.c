#include "../types/movie.h"

/* the same as its method 0x14 */
GAME_FN(0x54be40, THISCALL, uint32_t, Movie_Resume, (Movie *self)) {
    guest_shift(4);   /* a jmp */
    return VCALL(self, MOVIE_PLAY);
}
