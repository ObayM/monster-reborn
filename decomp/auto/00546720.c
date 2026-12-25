#include "../types/picture.h"
#include "../pictures.h"

/* produces two size outputs from one of three sources (cached size, COM-style getters, or a thiscall interface) */
GAME_FN(0x546720, THISCALL, uint32_t, Picture_GetSize, (Picture *self, uint32_t *width, uint32_t *height)) {
    if (self->bmp_info != 0) {
        *width = FIELD(uint32_t, self->bmp_info, 0x04);    /* biWidth */
        *height = FIELD(uint32_t, self->bmp_info, 0x08);   /* biHeight */
        return 0;
    }
    if (self->ole != 0) {
        uint32_t ole = self->ole;
        CALL_STD(VIRTUAL(ole, 0x18), ole, width);          /* IPicture::get_Width, in HIMETRIC */
        ole = self->ole;
        CALL_STD(VIRTUAL(ole, 0x1c), ole, height);         /* IPicture::get_Height */
        uint32_t hdc = WIN32(GetDC, 0);
        uint32_t dpi = WIN32(GetDeviceCaps, hdc, 0x58);
        uint32_t v = *width;
        *width = WIN32(MulDiv, v, dpi, 2540);              /* HIMETRIC per inch */
        dpi = WIN32(GetDeviceCaps, hdc, 0x5a);
        v = *height;
        *height = WIN32(MulDiv, v, dpi, 2540);
        WIN32(ReleaseDC, 0, hdc);
        return 0;
    }
    if (self->module != 0) {
        uint8_t *frame = (uint8_t *)guest_frame();
        uint32_t file = self->file;
        FIELD(uint32_t, frame, 0x08) = file;
        uint32_t r = CALL_THIS(VIRTUAL(file, 0x30), file, 1, (uint32_t)(frame + 0x0c));
        r = CALL_THIS(VIRTUAL(file, 0x2c), file, r);
        CALL_STD(self->get_info, r);
        *width = FIELD(uint32_t, frame, 0x14);
        *height = FIELD(uint32_t, frame, 0x18);
        return 0;
    }
    return 1;
}
