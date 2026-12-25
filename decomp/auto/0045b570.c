#include "../types/text_layout.h"

/* copies a part's picture to the surface at 0x3cc */
GAME_FN(0x45b570, THISCALL, uint32_t, TextBox_DrawPart, (TextBox *self, uint8_t *part, uint32_t x, uint32_t y))
{
    return CALL_THIS(part[0x20] ? AT_Surface_BlitConvert : AT_Surface_CopyKeyed, &self->surface,
                     FIELD(uint32_t, part, 0), FIELD(uint32_t, part, 0x14) + x, FIELD(uint32_t, part, 0x18) + y,
                     part + 4, 0, 0);
}
