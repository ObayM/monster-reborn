/* Drawing text into a picture, smooth edges */
#include "../types/canvas.h"
#include "../types/font.h"

/* a text image: a canvas reference, the font to draw with, and the vertical flag TextImage_SetVertical writes */
typedef struct TextImage {
    CanvasRef canvas_ref;   /* 0x00 */
    Font font;              /* 0x0c */
    uint32_t unknown_58;    /* 0x58 */
    uint32_t unknown_5c;    /* 0x5c */
    uint8_t vertical;       /* 0x60 */
} TextImage;

/* Sets up the text image: a canvas reference plus a font, and the vertical flag cleared. */
GAME_FN(0x560e50, THISCALL, uint32_t, TextImage_Init, (TextImage *self)) {
    CALL(CanvasRef_Construct, &self->canvas_ref);
    CALL(Font_Construct, &self->font);
    self->canvas_ref.vtbl = ADDR(TextImage_Vtable);
    self->unknown_58 = 0;
    self->unknown_5c = 0;
    self->vertical = 0;
    CALL(Canvas_SetUseDib, self->canvas_ref.canvas, 1);
    return (uint32_t)self;
}

GAME_FN(0x560ec0, THISCALL, void, TextImage_SetVertical, (uint32_t thisPtr, uint8_t value)) {
    *(uint8_t *)(thisPtr + 0x60) = value;
}

typedef struct Draw_TextImage {
    uint32_t vtbl;          /* 0x00 */
    uint32_t unknown_04;    /* 0x04 */
    Canvas *canvas;         /* 0x08  the image's own canvas */
    Font font;              /* 0x0c  its face is swapped for a vertical one while drawing */
    int32_t draw_x;         /* 0x58 */
    int32_t draw_y;         /* 0x5c */
    uint8_t vertical;       /* 0x60  draw the text rotated */
} Draw_TextImage;
_Static_assert(offsetof(Draw_TextImage, canvas) == 0x08, "TextImage.canvas");
_Static_assert(offsetof(Draw_TextImage, font) == 0x0c, "TextImage.font");
_Static_assert(offsetof(Draw_TextImage, draw_x) == 0x58, "TextImage.draw_x");
_Static_assert(offsetof(Draw_TextImage, vertical) == 0x60, "TextImage.vertical");

enum { TEXTIMAGE_GET_SIZE = 0x38, TEXTIMAGE_CREATE = 0x68 };

enum { CANVAS_ALPHA_FLAG = 0x90 };

/* The text was just redrawn, so the canvas counts as having no alpha. */
static void ClearAlphaFlag(Canvas *canvas)
{
    uint8_t *flag = (uint8_t *)VCALL(canvas, CANVAS_ALPHA_FLAG);
    *flag = 0;
}

static void ReleaseText(uint8_t *text)
{
    if (text != NULL) {
        uint8_t users = *(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* Redraws the text image. With image->vertical set (vertical text) the text is drawn onto a scratch
 * canvas and copied rotated into the image's own canvas; returns 0, or 1/2 on failure. */
GAME_FN(0x560ed0, THISCALL, uint32_t, TextImage_Draw, (Draw_TextImage *image))
{
    Font *font = &image->font;
    uint32_t width, height, canvas_width, canvas_height;
    uint32_t text[4];       /* the face to restore afterwards, a std::string as raw fields */
    uint32_t at_face[4];    /* the face with '@' in front, filled by String_Prepend */
    uint32_t scratch[4];    /* a CanvasRef for the scratch canvas */
    uint32_t result;

    if (image->vertical == 0) {
        if ((uint8_t)CALL(Canvas_IsLoaded, image->canvas) == 0) {
            CALL(Font_Measure, font, &width, &height);
            if (width == 0 || height == 0) {
                height = 1;
                width = 1;
            }
            if (VCALL(image, TEXTIMAGE_CREATE, width, height, 0) != 0) {
                return 1;
            }
        }
        {
            uint32_t dc = CALL(Canvas_GetDC, image->canvas);
            CALL(Font_DrawText, font, dc, image->draw_x, image->draw_y);
        }
        ClearAlphaFlag(image->canvas);
        return 0;
    }

    /* copy the face text into a local string, and give the font a face that draws vertically */
    {
        const uint8_t *src = (const uint8_t *)font->face.text;
        uint32_t length = 0;
        int needs_at_face = 1;
        if (src == NULL) {
            src = (const uint8_t *)ADDR(String_Empty);
        }
        text[0] = 0;
        CALL(String_Tidy, text, 0);
        while (src[length] != 0) {
            length++;
        }
        if ((uint8_t)CALL(String_Reserve, text, length, 1) != 0) {
            uint8_t *dst = (uint8_t *)text[1];
            for (uint32_t i = 0; i < length; i++) {
                dst[i] = src[i];
            }
            CALL(String_SetLength, text, length);
        }
        if (text[2] != 0) {
            const uint8_t *p = (const uint8_t *)text[1];
            if (p == NULL) {
                p = (const uint8_t *)ADDR(String_Empty);
            }
            if (*p == '@') {
                needs_at_face = 0;
            }
        }
        if (needs_at_face) {
            uint32_t face = CALL(String_Prepend, at_face, '@', text);
            CALL(Font_SetFace, font, face);
            ReleaseText((uint8_t *)at_face[1]);
        }
    }

    if ((uint8_t)CALL(Canvas_IsLoaded, image->canvas) == 0) {
        CALL(Font_Measure, font, &width, &height);
        if (width == 0 || height == 0) {
            height = 1;
            width = 1;
        }
        /* the canvas is given the text's height and width the other way round */
        if (VCALL(image, TEXTIMAGE_CREATE, height, width, 0) != 0) {
            result = 1;
            goto done;
        }
    } else {
        VCALL(image, TEXTIMAGE_GET_SIZE, &width, &height);
    }

    {
        uint32_t offset_x = font->offset_x;
        uint32_t offset_y = font->offset_y;
        /* the offsets rotate with the text */
        CALL(Font_SetOffset, font, offset_y, -offset_x);
        CALL(CanvasRef_Construct, scratch);
        CALL(Canvas_SetUseDib, scratch[2], 1);
        if (CALL(Holder_CreateCleared, scratch, width, height, 0) != 0) {
            CALL(CanvasRef_Destruct, scratch);
            result = 2;
            goto done;
        }
        {
            uint32_t dc = CALL(Canvas_GetDC, scratch[2]);
            CALL(Font_DrawText, font, dc, image->draw_x, image->draw_y);
        }
        VCALL(image, TEXTIMAGE_GET_SIZE, &canvas_width, &canvas_height);

        /* copy the scratch canvas into the image's canvas, one rotated column at a time */
        for (int32_t row = 0; row < (int32_t)height; row++) {
            uint32_t dst_pixels = CALL(Canvas_GetPixels, image->canvas);
            uint32_t *dst = (uint32_t *)(dst_pixels + (canvas_width - (uint32_t)row) * 4 - 4);
            uint32_t scratch_canvas = scratch[2];
            int32_t *bounds = (int32_t *)CALL(Canvas_GetBounds, scratch_canvas);
            uint32_t src_pixels = CALL(Canvas_GetPixels, scratch_canvas);
            uint32_t *src = (uint32_t *)(src_pixels + bounds[2] * (uint32_t)row * 4);
            for (int32_t col = 0; col < (int32_t)width; col++, dst += canvas_width) {
                uint32_t pixel = *src;
                src++;
                *dst = pixel;
            }
        }
        CALL(Font_SetOffset, font, offset_x, offset_y);
        ClearAlphaFlag(image->canvas);
        CALL(CanvasRef_Destruct, scratch);
        result = 0;
    }

done:
    CALL(Font_SetFace, font, text);
    CALL(String_Tidy, text, 1);
    return result;
}

/* Processes a member string and conditionally replaces another string member before invoking a handler. */
typedef struct TempString TempString;

struct TempString {
    uint8_t allocator; /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint8_t *data;     /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(TempString, allocator) == 0 &&
               offsetof(TempString, data) == 4 &&
               offsetof(TempString, len) == 8 &&
               sizeof(TempString) == 16, "TempString");

/* drawn at twice the size and shrunk, for smooth edges */
GAME_FN(0x561250, THISCALL, uint32_t, TextImage_Draw2x, (uint8_t *self))
{
    TempString face;
    TempString atFace;
    uint32_t length;
    uint32_t reserved;
    uint32_t prepended;
    uint32_t drawn;
    uint32_t i;
    uint8_t skip;
    uint8_t *src;
    uint8_t *dst;
    uint8_t *p;

    if (*(uint8_t *)(self + 0x60) == 0) {
        return CALL(TextImage_DrawAcross2x, self);
    }

    src = *(uint8_t **)(self + 0x38);
    if (src == 0) {
        src = (uint8_t *)ADDR(String_Empty);
    }

    face.allocator = (uint8_t)ORIG_STACK(uint8_t, 0xb);

    (void)CALL(String_Tidy, &face, 0);

    length = 0;
    while (src[length] != 0) {
        length++;
    }

    reserved = CALL(String_Reserve, &face, length, 1);
    if ((uint8_t)reserved != 0) {
        dst = face.data;
        for (i = 0; i < length; i++) {
            dst[i] = src[i];
        }
        face.len = length;
        dst[length] = 0;
    }

    skip = 0;
    if (face.len != 0) {
        p = face.data;
        if (p == 0) {
            p = (uint8_t *)ADDR(String_Empty);
        }
        if (*p == '@') {
            skip = 1;
        }
    }

    if (!skip) {
        prepended = CALL(String_Prepend, &atFace, 0x40, &face);
        (void)CALL(Font_SetFace, self + 0xc, prepended);

        p = atFace.data;
        if (p != 0) {
            uint8_t rc = *(p - 1);
            if (rc == 0 || rc == 0xff) {
                (void)CALL(Mem_Free, p - 1);
            } else {
                *(p - 1) = (uint8_t)(rc - 1);
            }
        }
    }

    drawn = CALL(TextImage_DrawDown2x, self);
    (void)CALL(Font_SetFace, self + 0xc, &face);

    p = face.data;
    if (p != 0) {
        uint8_t rc = *(p - 1);
        if (rc == 0 || rc == 0xff) {
            (void)CALL(Mem_Free, p - 1);
        } else {
            *(p - 1) = (uint8_t)(rc - 1);
        }
    }

    return drawn;
}

/* Draws the text downward, adding a leading '@' to the font face unless it already has one */
typedef struct StrObj {
    uint8_t alloc;     /* 0x00 */
    char *ptr;         /* 0x04 */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, ptr) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, cap) == 0xc, "StrObj");

static void StrObj_Release(char *text) {
    if (text != 0) {
        uint8_t *header = (uint8_t *)text - 1;
        uint8_t users = *header;
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, header);
        } else {
            *header = (uint8_t)(users - 1);
        }
    }
}

GAME_FN(0x5613c0, THISCALL, uint32_t, TextImage_Draw4x, (uint8_t *self)) {
    char *src;
    StrObj face, marked_face;
    uint32_t len, ok, face_len, marked, res;
    int already_marked;

    if (FIELD(uint8_t, self, 0x60) == 0)
        return CALL(TextImage_DrawAcross4x, self);

    src = (char *)FIELD(uint32_t, self, 0x38);
    if (src == 0)
        src = (char *)ADDR(String_Empty);

    face.alloc = ORIG_STACK(uint8_t, 0xb);
    CALL(String_Tidy, &face, 0);

    len = 0;
    while (src[len] != '\0')
        len++;

    ok = CALL(String_Reserve, &face, len, 1);
    if ((ok & 0xff) != 0) {
        char *dst = face.ptr;
        uint32_t i;
        for (i = 0; i < len; i++)
            dst[i] = src[i];
        face.len = len;
        dst[len] = '\0';
    }

    face_len = face.len;
    already_marked = 0;
    if (face_len != 0) {
        uint8_t *text = (uint8_t *)face.ptr;
        if (text == 0)
            text = (uint8_t *)ADDR(String_Empty);
        if (*text == '@')
            already_marked = 1;
    }

    if (!already_marked) {
        marked = CALL(String_Prepend, &marked_face, '@', &face);
        CALL(Font_SetFace, self + 0xc, marked);
        StrObj_Release(marked_face.ptr);
    }

    res = CALL(TextImage_DrawDown4x, self);
    CALL(Font_SetFace, self + 0xc, &face);
    StrObj_Release(face.ptr);
    return res;
}
