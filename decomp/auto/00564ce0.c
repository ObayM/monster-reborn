#include "../types/font.h"

/* A temporary TextImage built on the stack: CanvasRef part, its Font, two more fields */
typedef struct TempObj564ce0 {
    uint32_t vtbl;      /* 0x00 */
    uint32_t f04;       /* 0x04 */
    uint32_t f08;       /* 0x08 */
    Font font;          /* 0x0c */
    uint32_t f58;       /* 0x58 */
    uint32_t f5c;       /* 0x5c */
    uint8_t b60;        /* 0x60 */
} TempObj564ce0;
_Static_assert(sizeof(TempObj564ce0) == 0x64
    && offsetof(TempObj564ce0, font) == 0x0c,
    "TempObj564ce0 layout");

/* Draws the sprite's text through a temporary TextImage that carries a copy of its font */
GAME_FN(0x564ce0, THISCALL, uint32_t, TextSprite_Draw4x, (uint8_t *self)) {
    Font *sprite_font = (Font *)(self + 0x80);
    uint32_t vtbl = FIELD(uint32_t, self, 0);
    if ((CALL_THIS(*(const uint32_t *)(vtbl + 0x3c), self) & 0xffu) == 0) {
        uint32_t width, height;
        CALL(Font_Measure, sprite_font, &width, &height);
        if (width == 0 || height == 0) {
            width = 1;
            height = 1;
        }
        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t swap = width;
            width = height;
            height = swap;
        }
        vtbl = FIELD(uint32_t, self, 0);
        if (CALL_THIS(*(const uint32_t *)(vtbl + 0x68), self, width, height, 1) != 0) {
            return 1;
        }
    }

    TempObj564ce0 obj;

    CALL(TextImage_Init, &obj);

    CALL(String_AssignSub, &obj.font.text, self + 0x84, 0, String_NoPosition);

    obj.font.quality = sprite_font->quality;
    obj.font.color2 = sprite_font->color2;
    obj.font.color1 = sprite_font->color1;
    obj.font.back_color = sprite_font->back_color;
    obj.font.height = sprite_font->height;

    CALL(String_AssignSub, &obj.font.face, self + 0xa8, 0, String_NoPosition);

    obj.font.line_height = sprite_font->line_height;
    obj.font.weight = sprite_font->weight;
    obj.font.italic = sprite_font->italic;
    obj.font.underline = sprite_font->underline;
    obj.font.strikeout = sprite_font->strikeout;
    obj.font.offset_x = sprite_font->offset_x;
    obj.font.offset_y = sprite_font->offset_y;
    obj.f58 = FIELD(uint32_t, self, 0xcc);
    obj.f5c = FIELD(uint32_t, self, 0xd0);

    uint32_t vertical = (ORIG_STACK(uint32_t, 0x0c) & 0xffffff00u) | (uint32_t)FIELD(uint8_t, self, 0xd4);

    CALL(TextImage_SetVertical, &obj, vertical);
    CALL(TextImage_Draw4x, &obj);
    CALL(Blit_DispatchByMode, self, &obj, 0, 0, 0, 0, 0);

    FIELD(uint32_t, self, 0xd8) = 3;
    obj.vtbl = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, &obj.font);
    CALL(CanvasRef_Destruct, &obj);
    return 0;
}
