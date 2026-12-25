#include "../types/font.h"

/* constructor: empties the two strings, sets vtable Font_Vtable, and applies default settings */
GAME_FN(0x544940, THISCALL, uint32_t, Font_Construct, (Font *self)) {
    uint8_t pad = ORIG_STACK(uint8_t, 0xb);
    self->text.alloc = pad;
    String_Reset(&self->text);
    self->face.alloc = pad;
    String_Reset(&self->face);
    self->unknown_00 = ADDR(Font_Vtable);
    CALL(Font_SetHeight, self, 0x10);
    CALL(Font_SetLineHeight, self, 0x14);
    CALL(Font_SetFaceByIndex, self, 0);
    CALL(Font_SetColor, self, 0xffffff);
    CALL(Font_SetShadowColor, self, 0x808080);
    CALL(Font_SetBackColor, self, 0xffffffff);
    CALL(Font_SetQuality, self, 2);
    CALL(Font_SetWeight, self, 0x12c);
    CALL(Font_SetItalic, self, 0);
    CALL(Font_SetUnderline, self, 0);
    CALL(Font_SetStrikeout, self, 0);
    CALL(Font_SetOffset, self, 2, 2);
    return (uint32_t)(uintptr_t)self;
}
