#include "../types/movie.h"

/* only positive sizes change the stored width and height */
GAME_FN(0x54beb0, THISCALL, void, Movie_SetSize, (Movie *self, int32_t width, int32_t height, uint32_t stretch)) {
    if (width > 0) {
        self->width = width;
    }
    if (height > 0) {
        self->height = height;
    }
    self->stretch = (uint8_t)stretch;
}
