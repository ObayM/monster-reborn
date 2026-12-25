#include "../types/surface.h"

/* Text_Release() with the text taken as a number */
static void release_text(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* Loads a picture with alpha into the surface, converting it with the blitter for its format */
GAME_FN(0x4ab460, THISCALL, uint32_t, Surface_LoadWithAlpha, (Surface *self, uint32_t name_0, uint32_t name_1, uint32_t name_2, uint32_t name_3)) {
    uint32_t name[4];
    uint32_t copy[4] = {0, 0, 0, 0};
    uint32_t canvas_ref[3] = {0, 0, 0};
    uint32_t width = 0, height = 0;
    uint32_t clip[21] = {0};
    uint32_t result;
    uint32_t source;
    uint32_t mode;

    name[0] = name_0; name[1] = name_1; name[2] = name_2; name[3] = name_3;

    CALL(CanvasRef_Construct, canvas_ref);
    CALL(Canvas_SetUseDib, canvas_ref[2], 1);
    CALL(String_CopyConstruct, copy, name);
    result = CALL(ImageLoader_Load, canvas_ref, copy[0], copy[1], copy[2], copy[3], 0);
    if (result != 0) {
        CALL(CanvasRef_Destruct, canvas_ref);
        CALL(String_Tidy, name, 1);
        return result;
    }

    CALL(Canvas_GetSize, canvas_ref[2], &width, &height);
    VCALL(self, SURFACE_CREATE, width, height, 1, 0);
    if (CALL(Surface_Lock, self) != 0) {
        CALL(CanvasRef_Destruct, canvas_ref);
        CALL(String_Tidy, name, 1);
        return 1;
    }
    source = canvas_ref[2] + 0x2c;      /* the canvas from its ready flag on is what the blitters take */
    mode = self->format;
    if (*(uint8_t *)source == 0) {
        CALL(Surface_Unlock, self);
        CALL(CanvasRef_Destruct, canvas_ref);
        CALL(String_Tidy, name, 1);
        return 1;
    }

    switch (mode) {
    case PIXELS_ALPHA565: {
        uint32_t target = (uint32_t)self + 0xc;
        if (CALL(Blit_ClipSetup, target, source, 0, 0, clip, 0, 0, 0) == 0) {
            uint32_t copy_width = clip[7] - clip[5];
            int32_t copy_height = (int32_t)(clip[8] - clip[6]);
            uint32_t dst_pitch = FIELD(uint32_t, target, 8);
            uint32_t src_pitch = FIELD(uint32_t, source, 8);
            uint32_t src_row_tail = src_pitch - (clip[3] - clip[1]) * 4;
            uint32_t dst_row_tail = dst_pitch - copy_width * 4;
            uint32_t src = FIELD(uint32_t, source, 4) + clip[2] * src_pitch + clip[1] * 4;
            uint32_t dst = FIELD(uint32_t, target, 4) + clip[6] * dst_pitch + clip[5] * 4;
            if (*(uint8_t *)&clip[0] != 0) {
                int32_t blocks = (int32_t)copy_width >> 3;
                uint32_t rest = copy_width & 7;
                uint32_t src_advance = src_row_tail + rest * 4;
                uint32_t dst_advance = dst_row_tail + rest * 4;
                for (int32_t y = 0; y < copy_height; y++) {
                    for (int32_t block = 0; block < blocks; block++) {
                        for (int k = 0; k < 8; k++)
                            CALL(Pixel16A_From32, dst + 4 * k, src + 4 * k);
                        dst += 0x20;
                        src += 0x20;
                    }
                    if ((int32_t)rest > 0) {
                        uint32_t d = dst;
                        uint32_t s = src;
                        uint32_t n = rest;
                        do {
                            CALL(Pixel16A_From32, d, s);
                            d += 4;
                            s += 4;
                            n--;
                        } while (n != 0);
                    }
                    dst += dst_advance;
                    src += src_advance;
                }
            } else {
                uint32_t src_pixel_step = clip[16] * 4;
                uint32_t src_row_step = src_pitch * clip[20];
                uint32_t x_init = clip[13];
                uint32_t x_inc = clip[14];
                uint32_t x_wrap = clip[15];
                uint32_t y_inc = clip[18];
                uint32_t y_wrap = clip[19];
                uint32_t y_err = clip[17];
                for (int32_t y = 0; y < copy_height; y++) {
                    uint32_t row_src;
                    uint32_t x_err;
                    y_err += y_inc;
                    if ((int32_t)y_err >= 0) {
                        src += src_pitch;
                        y_err -= y_wrap;
                    }
                    row_src = src;
                    x_err = x_init;
                    if ((int32_t)copy_width > 0) {
                        uint32_t d = dst;
                        uint32_t n = copy_width;
                        do {
                            x_err += x_inc;
                            if ((int32_t)x_err >= 0) {
                                src += 4;
                                x_err -= x_wrap;
                            }
                            CALL(Pixel16A_From32, d, src);
                            src += src_pixel_step;
                            d += 4;
                            n--;
                        } while (n != 0);
                    }
                    src = row_src + src_row_step;
                    dst += dst_pitch;
                }
            }
        }
        break;
    }
    case PIXELS_ALPHA555:
        CALL(Blit_0x4ad0e0, copy, source, copy, (uint32_t)self + 0xc, copy, 0, 0, 0, 0, 0);
        break;
    case PIXELS_RGBA32:
        CALL(Blit_0x4ba020, copy, source, copy, (uint32_t)self + 0xc, copy, 0, 0, 0, 0, 0);
        break;
    case PIXELS_BGRA32:
        CALL(Blit_0x4ad580, copy, source, copy, (uint32_t)self + 0xc, copy, 0, 0, 0, 0, 0);
        break;
    }

    CALL(Surface_Unlock, self);
    CALL(CanvasRef_Destruct, canvas_ref);
    release_text(name[1]);
    return 0;
}
