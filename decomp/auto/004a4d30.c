#include "../types/dib.h"

/* copies the size out of the Dib; returns 1 (and writes nothing) if it has no memory DC */
GAME_FN(0x4a4d30, THISCALL, uint32_t, Dib_GetSize, (Dib *self, uint32_t *outWidth, uint32_t *outHeight)) {
    if (self->dc == 0) {
        return 1;
    }
    *outWidth = self->width;
    *outHeight = self->height;
    return 0;
}
