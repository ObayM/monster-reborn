#include "../decomp.h"

/* constructor: initializes two vector-like members, sets vtable Font_Vtable, and applies default settings */
GAME_FN(0x544940, THISCALL, uint32_t, Font_Construct, (uint32_t self)) {
    uint8_t pad = ORIG_STACK(uint8_t, 0xb);
    FIELD(uint8_t, self, 0x4) = pad;
    FIELD(uint32_t, self, 0x8) = 0;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x28) = pad;
    FIELD(uint32_t, self, 0x2c) = 0;
    FIELD(uint32_t, self, 0x30) = 0;
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint32_t, self, 0) = STR(0x5dc8b0, " JT");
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
    return self;
}
