#include "../types/picture.h"

/* frees the two LocalAlloc'd buffers at +0x28 and +0x2c and clears the pointers */
GAME_FN(0x546870, THISCALL, void, Picture_FreeBitmap, (Picture *self)) {
    if (self->bits_handle != 0) {
        WIN32(LocalFree, self->bits_handle);
        self->bits_handle = 0;
    }
    if (self->info_handle != 0) {
        WIN32(LocalFree, self->info_handle);
        self->info_handle = 0;
    }
}
