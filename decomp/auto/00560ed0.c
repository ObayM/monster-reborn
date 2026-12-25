#include "../decomp.h"

/* reads a virtual function entry by its byte offset in the object's vtable */
static uint32_t VTable_Slot(uint8_t *obj, uint32_t offset) {
    return FIELD(uint32_t, (uint8_t *)FIELD(uint32_t, obj, 0), offset);
}

/* Redraws the text image. With self+0x60 set (vertical text) the text is drawn onto a scratch
 * canvas and copied rotated into the image's own canvas; returns 0, or 1/2 on failure. */
GAME_FN(0x560ed0, THISCALL, uint32_t, TextImage_Draw, (uint8_t *self)) {
    uint8_t *font = self + 0xc;
    uint32_t width, height, canvas_width, canvas_height;
    uint32_t text[4];       /* a std::string, kept as its raw fields */
    uint32_t at_face[4];    /* another one, filled by String_Prepend */
    uint32_t scratch[4];    /* a CanvasRef */
    uint32_t result;

    if (FIELD(uint8_t, self, 0x60) == 0) {
        if ((uint8_t)CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 8)) == 0) {
            CALL(Font_Measure, font, &width, &height);
            if (width == 0 || height == 0) {
                height = 1;
                width = 1;
            }
            if (CALL_THIS(VTable_Slot(self, 0x68), self, width, height, 0) != 0)
                return 1;
        }
        {
            uint32_t dc = CALL(Canvas_GetDC, FIELD(uint32_t, self, 8));
            CALL(Font_DrawText, font, dc, FIELD(uint32_t, self, 0x58), FIELD(uint32_t, self, 0x5c));
        }
        {
            uint8_t *canvas = (uint8_t *)FIELD(uint32_t, self, 8);
            uint8_t *flag = (uint8_t *)CALL_THIS(VTable_Slot(canvas, 0x90), canvas);
            *flag = 0;
        }
        return 0;
    }

    /* copy the text at self+0x38 into a local string, and give the font a face that draws vertically */
    {
        const uint8_t *src = (const uint8_t *)FIELD(uint32_t, self, 0x38);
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

    if ((uint8_t)CALL(Canvas_IsLoaded, FIELD(uint32_t, self, 8)) == 0) {
        CALL(Font_Measure, font, &width, &height);
        if (width == 0 || height == 0) {
            height = 1;
            width = 1;
        }
        if (CALL_THIS(VTable_Slot(self, 0x68), self, height, width, 0) != 0) {
            result = 1;
            goto done;
        }
    } else {
        CALL_THIS(VTable_Slot(self, 0x38), self, &width, &height);
    }

    {
        uint32_t offset_x = FIELD(uint32_t, self, 0x50);
        uint32_t offset_y = FIELD(uint32_t, self, 0x54);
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
            CALL(Font_DrawText, font, dc, FIELD(uint32_t, self, 0x58), FIELD(uint32_t, self, 0x5c));
        }
        CALL_THIS(VTable_Slot(self, 0x38), self, &canvas_width, &canvas_height);

        /* copy the scratch canvas into the image's canvas, one rotated column at a time */
        {
            int32_t row = 0;
            if ((int32_t)height > 0) {
                do {
                    uint32_t dst_pixels = CALL(Canvas_GetPixels, FIELD(uint32_t, self, 8));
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
            uint8_t *canvas = (uint8_t *)FIELD(uint32_t, self, 8);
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
