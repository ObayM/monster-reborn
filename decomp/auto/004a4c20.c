#include "../types/dib.h"

/* releases the memory DC and the bitmap a Dib holds, and clears the bits pointer */
GAME_FN(0x4a4c20, THISCALL, uint32_t, Dib_Release, (Dib *self)) {
    if (self->dc != 0) {
        WIN32(DeleteDC, self->dc);
        self->dc = 0;
    }
    if (self->bitmap != 0) {
        WIN32(DeleteObject, self->bitmap);
        self->bitmap = 0;
    }
    self->bits = NULL;
    return 0;
}
