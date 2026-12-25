#include "../types/canvas.h"
#include "../types/font.h"

/* Draws the sprite's text at twice the size through a temporary TextImage, which comes out shrunk for smooth edges. */
GAME_FN(0x564af0, THISCALL, uint32_t, TextSprite_Draw2x, (uint8_t *self)) {
    Font *font = &FIELD(Font, self, 0x80);
    uint32_t width = ORIG_STACK(uint32_t, 0x04);
    uint32_t height = ORIG_STACK(uint32_t, 0x08);
    uint32_t vertical = ORIG_STACK(uint32_t, 0x0c);
    /* a TextImage built on the stack for this one draw: a CanvasRef head, then the Font at 0x0c */
    uint32_t obj[25];
    uint8_t *ob = (uint8_t *)obj;
    CanvasRef *image = (CanvasRef *)ob;
    Font *image_font = (Font *)(ob + 0x0c);

    obj[0]  = ORIG_STACK(uint32_t, 0x10);
    obj[1]  = ORIG_STACK(uint32_t, 0x14);
    obj[2]  = ORIG_STACK(uint32_t, 0x18);
    obj[3]  = ORIG_STACK(uint32_t, 0x1c);
    obj[4]  = ORIG_STACK(uint32_t, 0x20);
    obj[5]  = ORIG_STACK(uint32_t, 0x24);
    obj[6]  = ORIG_STACK(uint32_t, 0x28);
    obj[7]  = ORIG_STACK(uint32_t, 0x2c);
    obj[8]  = ORIG_STACK(uint32_t, 0x30);
    obj[9]  = ORIG_STACK(uint32_t, 0x34);
    obj[10] = ORIG_STACK(uint32_t, 0x38);
    obj[11] = ORIG_STACK(uint32_t, 0x3c);
    obj[12] = ORIG_STACK(uint32_t, 0x40);
    obj[13] = ORIG_STACK(uint32_t, 0x44);
    obj[14] = ORIG_STACK(uint32_t, 0x48);
    obj[15] = ORIG_STACK(uint32_t, 0x4c);
    obj[16] = ORIG_STACK(uint32_t, 0x50);
    obj[17] = ORIG_STACK(uint32_t, 0x54);
    obj[18] = ORIG_STACK(uint32_t, 0x58);
    obj[19] = ORIG_STACK(uint32_t, 0x5c);
    obj[20] = ORIG_STACK(uint32_t, 0x60);
    obj[21] = ORIG_STACK(uint32_t, 0x64);
    obj[22] = ORIG_STACK(uint32_t, 0x68);
    obj[23] = ORIG_STACK(uint32_t, 0x6c);

    if ((uint8_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x3c), self) == 0) {
        CALL(Font_Measure, font, &width, &height);

        if (width == 0 || height == 0) {
            width = 1;
            height = 1;
        }

        if (FIELD(uint8_t, self, 0xd4) != 0) {
            uint32_t swapped = width;
            width = height;
            height = swapped;
        }

        if (CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self, 0), 0x68), self, width, height, 1) != 0)
            return 1;
    }

    CALL(TextImage_Init, image);

    CALL(String_AssignSub, &image_font->text, &font->text, 0, String_NoPosition);
    image_font->quality = font->quality;
    image_font->color1 = font->color1;
    image_font->back_color = font->back_color;
    image_font->color2 = font->color2;
    image_font->height = font->height;

    CALL(String_AssignSub, &image_font->face, &font->face, 0, String_NoPosition);

    image_font->weight = font->weight;
    image_font->line_height = font->line_height;
    image_font->strikeout = font->strikeout;
    image_font->italic = font->italic;
    FIELD(uint32_t, ob, 0x58) = FIELD(uint32_t, self, 0xcc);
    image_font->underline = font->underline;
    vertical = (vertical & 0xffffff00) | FIELD(uint8_t, self, 0xd4);
    image_font->offset_x = font->offset_x;
    image_font->offset_y = font->offset_y;
    FIELD(uint32_t, ob, 0x5c) = FIELD(uint32_t, self, 0xd0);

    CALL(TextImage_SetVertical, image, vertical);
    CALL(TextImage_Draw2x, image);
    CALL(Blit_DispatchByMode, self, image, 0, 0, 0, 0, 0);

    FIELD(uint32_t, self, 0xd8) = 2;
    image->vtbl = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, image_font);
    CALL(CanvasRef_Destruct, image);

    return 0;
}
