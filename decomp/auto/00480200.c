#include "../types/number_font.h"

/* asks the glyph strip for its size and divides the width by the column count */
GAME_FN(0x480200, THISCALL, int32_t, NumberFont_GetDigitWidth, (NumberFont *self)) {
    int32_t size[2] = { 0, 0 };
    Surface *glyphs = self->glyphs;
    VCALL(glyphs, SURFACE_GET_SIZE, &size[0], &size[1]);
    return size[0] / self->columns;
}
