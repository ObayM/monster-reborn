#include "../types/canvas.h"
#include "../types/font.h"

typedef struct TextImage {
    CanvasRef ref;
    Font font;                  /* 0x0c */
    uint32_t unknown_58;
    uint32_t unknown_5c;
} TextImage;

typedef struct TextSprite {
    uint32_t vtbl;
    uint8_t unknown_04[0x7c];
    Font font;                  /* 0x80 */
    uint32_t unknown_cc;
    uint32_t unknown_d0;
    uint8_t vertical;           /* 0xd4 */
    uint32_t drawn;             /* 0xd8 */
} TextSprite;

/* the sprite's stack frame */
typedef struct DrawFrame {
    uint32_t unused;
    uint32_t width;
    uint32_t height;
    uint8_t vertical;
    TextImage image;
    uint32_t pad[4];
} DrawFrame;

/* Measures the sprite's text, sizes itself to it, then renders it through a scratch TextImage. */
GAME_FN(0x564900, THISCALL, uint32_t, TextSprite_Draw, (uint32_t self)) {
    TextSprite *sprite = (TextSprite *)self;
    DrawFrame frame;

    if ((uint8_t)VCALL(sprite, 0x3c) == 0) {
        CALL(Font_Measure, &sprite->font, &frame.width, &frame.height);
        uint32_t width = frame.width;
        uint32_t height;
        if (width == 0 || (height = frame.height) == 0) {
            height = 1;
            width = 1;
            frame.height = height;
            frame.width = width;
        }
        if (sprite->vertical != 0) {
            uint32_t swap = width;
            width = height;
            height = swap;
            frame.width = width;
            frame.height = height;
        }
        if (VCALL(sprite, 0x68, width, height, 0) != 0)
            return 1;
    }

    TextImage *image = &frame.image;
    CALL(TextImage_Init, image);
    CALL(String_AssignSub, &image->font.text, &sprite->font.text, 0, String_NoPosition);
    image->font.quality = sprite->font.quality;
    image->font.color1 = sprite->font.color1;
    image->font.back_color = sprite->font.back_color;
    image->font.color2 = sprite->font.color2;
    image->font.height = sprite->font.height;
    CALL(String_AssignSub, &image->font.face, &sprite->font.face, 0, String_NoPosition);
    image->font.weight = sprite->font.weight;
    image->font.line_height = sprite->font.line_height;
    image->font.strikeout = sprite->font.strikeout;
    image->font.italic = sprite->font.italic;
    image->font.offset_x = sprite->font.offset_x;
    image->font.underline = sprite->font.underline;
    image->unknown_58 = sprite->unknown_cc;
    frame.vertical = sprite->vertical;
    image->font.offset_y = sprite->font.offset_y;
    image->unknown_5c = sprite->unknown_d0;

    CALL(TextImage_SetVertical, image, frame.vertical);
    CALL(TextImage_Draw, image);
    CALL(Blit_DispatchByMode, sprite, image, 0, 0, 0, 0, 0);
    sprite->drawn = 1;

    image->ref.vtbl = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, &image->font);
    CALL(CanvasRef_Destruct, image);
    return 0;
}
