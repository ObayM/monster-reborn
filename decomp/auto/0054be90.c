#include "../types/movie.h"

GAME_FN(0x54be90, THISCALL, uint8_t, Movie_IsOpen, (Movie *self)) {
    return self->ready;
}
