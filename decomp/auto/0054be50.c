#include "../types/movie.h"

GAME_FN(0x54be50, THISCALL, uint8_t, Movie_GetModeByte, (Movie *self)) {
    return self->mode_byte;
}
