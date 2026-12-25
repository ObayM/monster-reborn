#include "../types/picture.h"
#include "../pictures.h"

/* resets state fields; releases the owned object, or frees the library and calls the virtual cleanup */
GAME_FN(0x546820, THISCALL, uint32_t, Picture_Release, (Picture *self)) {
    self->bmp_info = 0;
    self->bmp = 0;
    self->bmp_bits = 0;
    if (self->ole != 0) {
        uint32_t ole = self->ole;
        uint32_t r = CALL_STD(VIRTUAL(ole, 0x08), ole);    /* Release */
        self->ole = 0;
        return r != 0;
    }
    if (self->module != 0) {
        WIN32(FreeLibrary, self->module);
        self->module = 0;
    }
    CALL_THIS(VIRTUAL(self, 0x28), self);
    return 0;
}
