#include "../types/canvas.h"
#include "../types/font.h"

typedef struct TextImage {
    uint32_t vtbl;          /* 0x00 */
    uint32_t unknown_04;    /* 0x04 */
    Canvas *canvas;         /* 0x08  the image's own canvas */
    Font font;              /* 0x0c  its face is swapped for a vertical one while drawing */
    int32_t draw_x;         /* 0x58 */
    int32_t draw_y;         /* 0x5c */
    uint8_t vertical;       /* 0x60  draw the text rotated */
} TextImage;
_Static_assert(offsetof(TextImage, canvas) == 0x08, "TextImage.canvas");
_Static_assert(offsetof(TextImage, font) == 0x0c, "TextImage.font");
_Static_assert(offsetof(TextImage, draw_x) == 0x58, "TextImage.draw_x");
_Static_assert(offsetof(TextImage, vertical) == 0x60, "TextImage.vertical");

/* reads a virtual function entry by its byte offset in the object's vtable */
static uint32_t VTable_Slot(void *obj, uint32_t offset) {
    return FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, obj, 0), offset);
}

/* Redraws the text image. With image->vertical set (vertical text) the text is drawn onto a scratch
 * canvas and copied rotated into the image's own canvas; returns 0, or 1/2 on failure. */
GAME_FN(0x560ed0, THISCALL, uint32_t, TextImage_Draw, (TextImage *image)) {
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
            if (CALL_THIS(VTable_Slot(image, 0x68), image, width, height, 0) != 0)
                return 1;
        }
        {
            uint32_t dc = CALL(Canvas_GetDC, image->canvas);
            CALL(Font_DrawText, font, dc, image->draw_x, image->draw_y);
        }
        {
            uint8_t *canvas = (uint8_t *)image->canvas;
            uint8_t *flag = (uint8_t *)CALL_THIS(VTable_Slot(canvas, 0x90), canvas);
            *flag = 0;
        }
        return 0;
    }

    /* copy the face text into a local string, and give the font a face that draws vertically */
    {
        const uint8_t *src = (const uint8_t *)FIELD(uint32_t, image, 0x38);
        uint32_t length = 0;
        int needs_at_face = 1;
        if (src == NULL)
            src = (const uint8_t *)ADDR(String_Empty);
        text[0] = 0;
        CALL(String_Tidy, text, 0);
        while (src[length] != 0)
            length++;
        if ((uint8_t)CALL(String_Reserve, text, length, 1) != 0) {
            uint8_t *dst = (uint8_t *)text[1];
            uint32_t i;
            for (i = 0; i < length; i++)
                dst[i] = src[i];
            CALL(String_SetLength, text, length);
        }
        if (text[2] != 0) {
            const uint8_t *p = (const uint8_t *)text[1];
            if (p == NULL)
                p = (const uint8_t *)ADDR(String_Empty);
            if (*p == '@')
                needs_at_face = 0;
        }
        if (needs_at_face) {
            uint32_t face = CALL(String_Prepend, at_face, '@', text);
            uint8_t *users;
            CALL(Font_SetFace, font, face);
            users = (uint8_t *)at_face[1];
            if (users != NULL) {
                uint8_t refs = *(users - 1);
                if (refs == 0 || refs == 0xff)
                    CALL(Mem_Free, users - 1);
                else
                    *(users - 1) = (uint8_t)(refs - 1);
            }
        }
    }

    if ((uint8_t)CALL(Canvas_IsLoaded, image->canvas) == 0) {
        CALL(Font_Measure, font, &width, &height);
        if (width == 0 || height == 0) {
            height = 1;
            width = 1;
        }
        /* the canvas is given the text's height and width the other way round */
        if (CALL_THIS(VTable_Slot(image, 0x68), image, height, width, 0) != 0) {
            result = 1;
            goto done;
        }
    } else {
        CALL_THIS(VTable_Slot(image, 0x38), image, &width, &height);
    }

    {
        uint32_t offset_x = FIELD(uint32_t, image, 0x50);
        uint32_t offset_y = FIELD(uint32_t, image, 0x54);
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
        CALL_THIS(VTable_Slot(image, 0x38), image, &canvas_width, &canvas_height);

        /* copy the scratch canvas into the image's canvas, one rotated column at a time */
        {
            int32_t row = 0;
            if ((int32_t)height > 0) {
                do {
                    uint32_t dst_pixels = CALL(Canvas_GetPixels, image->canvas);
                    uint32_t *dst = (uint32_t *)(dst_pixels + (canvas_width - (uint32_t)row) * 4 - 4);
                    uint32_t scratch_canvas = scratch[2];
                    uint32_t bounds = CALL(Canvas_GetBounds, scratch_canvas);
                    uint32_t src_pixels = CALL(Canvas_GetPixels, scratch_canvas);
                    uint32_t *src = (uint32_t *)(src_pixels + FIELD(uint32_t, (uint8_t *)bounds, 8) * (uint32_t)row * 4);
                    int32_t col = 0;
                    if ((int32_t)width > 0) {
                        do {
                            uint32_t pixel = *src;
                            src++;
                            *dst = pixel;
                            col++;
                            dst += canvas_width;
                        } while (col < (int32_t)width);
                    }
                    row++;
                } while (row < (int32_t)height);
            }
        }
        CALL(Font_SetOffset, font, offset_x, offset_y);
        {
            uint8_t *canvas = (uint8_t *)image->canvas;
            uint8_t *flag = (uint8_t *)CALL_THIS(VTable_Slot(canvas, 0x90), canvas);
            *flag = 0;
        }
        CALL(CanvasRef_Destruct, scratch);
        result = 0;
    }

done:
    CALL(Font_SetFace, font, text);
    CALL(String_Tidy, text, 1);
    return result;
}
