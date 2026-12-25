/* A sprite that shows text */
#include "../types/canvas.h"
#include "../types/font.h"

/* constructs a text sprite: Surface base with its own vtable, an embedded Font and the mode fields behind it */
GAME_FN(0x564860, THISCALL, uint8_t *, TextSprite_Init, (uint8_t *self)) {
    CALL(Surface_Construct, self);
    CALL(Font_Construct, self + 0x80);
    FIELD(uint32_t, self, 0) = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    FIELD(uint32_t, self, 0xcc) = 0;
    FIELD(uint32_t, self, 0xd0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    FIELD(uint8_t, self, 0xd4) = 0;
    return self;
}

/* draws the sprite with the routine its mode field asks for */
GAME_FN(0x5648d0, THISCALL, uint32_t, TextSprite_Redraw, (void *self)) {
    switch (FIELD(uint32_t, self, 0xd8)) {
    case 1:
        return CALL(TextSprite_Draw, self);
    case 2:
        return CALL(TextSprite_Draw2x, self);
    case 3:
        return CALL(TextSprite_Draw4x, self);
    default:
        return 0;
    }
}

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

/* Draws the sprite's text at twice the size through a temporary TextImage, which comes out shrunk for smooth edges. */
GAME_FN(0x564af0, THISCALL, uint32_t, TextSprite_Draw2x, (uint8_t *self)) {
    Font *font = &FIELD(Font, self, 0x80);
    uint32_t width = ORIG_STACK(uint32_t, 0x04);
    uint32_t height = ORIG_STACK(uint32_t, 0x08);
    uint32_t vertical = ORIG_STACK(uint32_t, 0x0c);

    /* a TextImage built on the stack for this one draw: a CanvasRef head, then the Font at 0x0c */
    uint32_t obj[25];
    CanvasRef *image = (CanvasRef *)obj;
    Font *image_font = (Font *)(obj + 3);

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

    if ((uint8_t)VCALL(self, 0x3c) == 0) {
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

        if (VCALL(self, 0x68, width, height, 1) != 0)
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
    FIELD(uint32_t, image, 0x58) = FIELD(uint32_t, self, 0xcc);
    image_font->underline = font->underline;
    vertical = (vertical & 0xffffff00) | FIELD(uint8_t, self, 0xd4);
    image_font->offset_x = font->offset_x;
    image_font->offset_y = font->offset_y;
    FIELD(uint32_t, image, 0x5c) = FIELD(uint32_t, self, 0xd0);

    CALL(TextImage_SetVertical, image, vertical);
    CALL(TextImage_Draw2x, image);
    CALL(Blit_DispatchByMode, self, image, 0, 0, 0, 0, 0);

    FIELD(uint32_t, self, 0xd8) = 2;
    image->vtbl = ADDR(TextImage_Vtable);
    CALL(Font_Destruct, image_font);
    CALL(CanvasRef_Destruct, image);

    return 0;
}

/* The sprite this draws from: its own Font, a vertical flag and some draw state */
typedef struct TextSprite564ce0 {
    uint32_t vtbl;              /* 0x00 */
    uint8_t unknown_04[0x7c];   /* 0x04 */
    Font font;                  /* 0x80 */
    uint32_t unknown_cc;        /* 0xcc */
    uint32_t unknown_d0;        /* 0xd0 */
    uint8_t vertical;           /* 0xd4 */
    uint32_t unknown_d8;        /* 0xd8 */
} TextSprite564ce0;
_Static_assert(offsetof(TextSprite564ce0, font) == 0x80
    && offsetof(TextSprite564ce0, vertical) == 0xd4,
    "TextSprite564ce0 layout");

/* A temporary TextImage built on the stack: CanvasRef part, its Font, two more fields */
typedef struct TempObj564ce0 {
    CanvasRef ref;      /* 0x00 */
    Font font;          /* 0x0c */
    uint32_t f58;       /* 0x58 */
    uint32_t f5c;       /* 0x5c */
    uint8_t b60;        /* 0x60 */
} TempObj564ce0;
_Static_assert(sizeof(TempObj564ce0) == 0x64
    && offsetof(TempObj564ce0, font) == 0x0c,
    "TempObj564ce0 layout");

/* Draws the sprite's text through a temporary TextImage that carries a copy of its font */
GAME_FN(0x564ce0, THISCALL, uint32_t, TextSprite_Draw4x, (TextSprite564ce0 *self)) {
    Font *sprite_font = &self->font;

    uint32_t vtbl = self->vtbl;
    if ((CALL_THIS(*(const uint32_t *)(vtbl + 0x3c), self) & 0xff) == 0) {
        uint32_t width, height;
        CALL(Font_Measure, sprite_font, &width, &height);
        if (width == 0 || height == 0) {
            width = 1;
            height = 1;
        }
        if (self->vertical != 0) {
            uint32_t swap = width;
            width = height;
            height = swap;
        }
        vtbl = self->vtbl;
        if (CALL_THIS(*(const uint32_t *)(vtbl + 0x68), self, width, height, 1) != 0) {
            return 1;
        }
    }

    TempObj564ce0 obj;
    CALL(TextImage_Init, &obj);

    CALL(String_AssignSub, &obj.font.text, &sprite_font->text, 0, String_NoPosition);
    obj.font.quality = sprite_font->quality;
    obj.font.color2 = sprite_font->color2;
    obj.font.color1 = sprite_font->color1;
    obj.font.back_color = sprite_font->back_color;
    obj.font.height = sprite_font->height;
    CALL(String_AssignSub, &obj.font.face, &sprite_font->face, 0, String_NoPosition);
    obj.font.line_height = sprite_font->line_height;
    obj.font.weight = sprite_font->weight;
    obj.font.italic = sprite_font->italic;
    obj.font.underline = sprite_font->underline;
    obj.font.strikeout = sprite_font->strikeout;
    obj.font.offset_x = sprite_font->offset_x;
    obj.font.offset_y = sprite_font->offset_y;
    obj.f58 = self->unknown_cc;
    obj.f5c = self->unknown_d0;

    uint32_t vertical = (ORIG_STACK(uint32_t, 0x0c) & 0xffffff00u) | (uint32_t)self->vertical;

    CALL(TextImage_SetVertical, &obj, vertical);
    CALL(TextImage_Draw4x, &obj);
    CALL(Blit_DispatchByMode, self, &obj, 0, 0, 0, 0, 0);

    self->unknown_d8 = 3;
    obj.ref.vtbl = ADDR(TextImage_Vtable);

    CALL(Font_Destruct, &obj.font);
    CALL(CanvasRef_Destruct, &obj.ref);
    return 0;
}

GAME_EMPTY_INIT(0x564ed0, TextSprite_StaticInit)
GAME_EMPTY_INIT(0x564f00, TextSprite_StaticInit2)
GAME_EMPTY_INIT(0x564f30, TextSprite_StaticInit3)
