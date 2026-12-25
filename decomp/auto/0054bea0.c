#include "../types/movie.h"

GAME_FN(0x54bea0, THISCALL, uint8_t, Movie_HasAudio, (Movie *self)) {
    return self->has_audio;
}
