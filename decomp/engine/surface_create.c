/* Pixels, loading pictures, creating buffers, color key, locking */
#include "../types/canvas.h"
#include "../types/display.h"
#include "../types/game_file.h"
#include "../pictures.h"
#include "../pixels.h"

/* Reads the pixel at (x, y) as a 24-bit color, 0xffffffff when outside the clip rectangle */
GAME_FN(0x4aa660, THISCALL, uint32_t, Surface_GetPixel, (Surface *self, int32_t x, int32_t y)) {
    if (CALL(Surface_Lock, self) != 0) {
        return 0;
    }
    if (x < 0 || y < 0 || x >= self->clip_right || y >= self->clip_bottom) {
        CALL(Surface_Unlock, self);
        return 0xffffffffu;
    }

    uint32_t format = self->format;
    uint8_t *row = self->pixels + self->pitch * y;
    uint32_t pixel;

    switch (format) {
    case PIXELS_565:
    case PIXELS_ALPHA565: {
        uint16_t *pix = (uint16_t *)(row + x * (format == PIXELS_565 ? 2 : 4));
        uint32_t raw = *pix;
        pixel = ((((raw >> 3) & 0xfc) | (((raw << 3) & 0xff) << 8)) << 8) | ((raw >> 8) & 0xf8);
        break;
    }
    case PIXELS_555:
    case PIXELS_ALPHA555: {
        uint16_t *pix = (uint16_t *)(row + x * (format == PIXELS_555 ? 2 : 4));
        uint32_t raw = *pix;
        pixel = ((((raw >> 2) & 0xf8) | (((raw << 3) & 0xff) << 8)) << 8) | ((raw >> 7) & 0xf8);
        break;
    }
    case PIXELS_RGB24: {
        uint8_t *pix = row + x * 3;
        pixel = (pix[0] << 16) | (pix[1] << 8) | pix[2];
        break;
    }
    case PIXELS_BGR24: {
        uint8_t *pix = row + x * 3;
        pixel = (pix[2] << 16) | (pix[1] << 8) | pix[0];
        break;
    }
    case PIXELS_RGB32:
    case PIXELS_RGBA32: {
        uint8_t *pix = row + x * 4;
        pixel = (pix[0] << 16) | (pix[1] << 8) | pix[2];
        break;
    }
    case PIXELS_BGR32:
    case PIXELS_BGRA32: {
        uint8_t *pix = row + x * 4;
        pixel = (pix[2] << 16) | (pix[1] << 8) | pix[0];
        break;
    }
    default:
        pixel = 0;
        break;
    }

    CALL(Surface_Unlock, self);
    return pixel;
}

/* Turns an RGB color into this surface's pixel format. */
GAME_FN(0x4aa8d0, THISCALL, uint32_t, Surface_PackColor, (Surface *self, uint32_t color)) {
    if (color == 0xffffffffu)
        return 0xffffffffu;

    uint32_t r = color & 0xff;
    uint32_t g = (color >> 8) & 0xff;
    uint32_t b = (color >> 16) & 0xff;

    switch (self->format) {
    case PIXELS_PALETTE:
        return color;
    case PIXELS_565:
    case PIXELS_ALPHA565: {
        uint32_t packed = (((g & 0xfc) | ((r & 0xf8) << 5)) << 3) & 0xffff;
        return packed | (b >> 3);
    }
    case PIXELS_555:
    case PIXELS_ALPHA555: {
        uint32_t packed = (((g & 0xf8) | ((r & 0xf8) << 5)) << 2) & 0xffff;
        return packed | (b >> 3);
    }
    case PIXELS_RGB24:
    case PIXELS_RGB32:
    case PIXELS_RGBA32:
        return (r << 16) | (g << 8) | b;
    case PIXELS_BGR24:
    case PIXELS_BGR32:
    case PIXELS_BGRA32:
        return color & 0xffffff;
    default:
        return 0xffffffff;
    }
}

/* probes the format-dependent pixel value at (x, y), comparing it with the stored key or returning packed bits */
GAME_FN(0x4aaa50, THISCALL, uint32_t, Surface_GetPixelOpacity, (Surface *self, int32_t x, int32_t y)) {
    uint32_t pitch;
    uint32_t row;
    uint32_t format;
    uint32_t result;
    uint8_t *pixel;

    if (CALL(Surface_Lock, self) != 0) {
        return 0;
    }

    if (x < 0 || y < 0 ||
        x >= self->clip_right ||
        y >= self->clip_bottom) {
        CALL(Surface_Unlock, self);
        return 0;
    }

    pitch = (uint32_t)self->pitch;
    row = (uint32_t)self->pixels + pitch * (uint32_t)y;
    format = self->format;

    switch (format) {
    case PIXELS_565:
    case PIXELS_555:
        pixel = (uint8_t *)(row + (uint32_t)x * 2u);
        result = *(uint16_t *)pixel;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGB24:
    case PIXELS_BGR24:
        pixel = (uint8_t *)(row + (uint32_t)x * 3u);
        result = *(uint32_t *)pixel & 0xffffffu;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGB32:
    case PIXELS_BGR32:
        pixel = (uint8_t *)(row + (uint32_t)x * 4u);
        result = *(uint32_t *)pixel;
        result = (result != self->key_pixel) ? 0xffu : 0u;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
        pixel = (uint8_t *)(row + 2u + (uint32_t)x * 4u);
        result = (uint32_t)*pixel << 4;
        CALL(Surface_Unlock, self);
        return result;

    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        pixel = (uint8_t *)(row + 3u + (uint32_t)x * 4u);
        result = *pixel;
        CALL(Surface_Unlock, self);
        return result;

    default:
        CALL(Surface_Unlock, self);
        return 0xffu;
    }
}

/* lets go of a string held in one of the 16-byte by-value buffers */
static void release_string(uint32_t *string)
{
    Text_Release((void *)(uintptr_t)string[1]);
}

/* lets go of both strings and passes the error on */
static uint32_t release_and_return(uint32_t *ending, uint32_t *name, uint32_t why)
{
    CALL(String_Tidy, ending, 1);
    CALL(String_Tidy, name, 1);
    return why;
}

/* reads the file and makes the surface its size (kind is what the new surface is for). 0 if it worked */
static uint32_t read_picture(Surface *self, CanvasRef *picture, uint32_t *name, uint32_t kind)
{
    uint32_t copy[4] = { 0 };
    CALL(CanvasRef_Construct, picture);
    CALL(Canvas_SetUseDib, picture->canvas, 1);
    guest_shift(-0x14);   /* the copy is made where the arguments go */
    CALL(String_CopyConstruct, copy, name);
    guest_shift(0x14);
    uint32_t error = CALL(ImageLoader_Load, picture, copy[0], copy[1], copy[2], copy[3], 0);
    if (!error) {
        uint32_t w, h;
        CALL(Canvas_GetSize, picture->canvas, &w, &h);
        if (!VCALL(self, SURFACE_CREATE, w, h, kind, 0)) return 0;
        error = 4;
    }
    CALL(CanvasRef_Destruct, picture);
    return error;
}

/* the same with the decoder that writes straight into the surface */
static uint32_t decode(Surface *self, uint32_t decoder, void *file)
{
    uint32_t w, h;
    if (VCALL(decoder, 0x00, file)) return 2;
    if (VCALL(decoder, 0x04, &w, &h)) return 3;
    if (VCALL(self, SURFACE_CREATE, w, h, 0, 0)) return 4;
    uint32_t dc = CALL(Surface_GetDC, self);
    if (!dc) return 5;
    uint32_t error = VCALL(decoder, 0x08, dc);
    CALL(Surface_ReleaseDC, self);
    if (error) return 6;
    if (VCALL(decoder, 0x10)) return 7;
    CALL(Surface_ClearAlphaRect, self);
    return 0;
}

/* loads a picture file into the surface. 0 if it worked, or if the name is "#notdefined#" */
GAME_FN(0x4aabc0, THISCALL, uint32_t, Surface_Load,
    (Surface *self, uint32_t name0, uint32_t name1, uint32_t name2, uint32_t name3, uint32_t unused))
{
    uint32_t name[4] = { name0, name1, name2, name3 };
    uint32_t ending[4] = { 0 };

    if (!CALL(String_CompareCStr, name, STR(0x5eca34, "#notdefined#"))) {
        CALL(String_Tidy, name, 1);
        return 0;
    }

    FIELD(uint8_t, ending, 0) = ORIG_STACK(uint8_t, 0x13);
    CALL(String_Tidy, ending, 0);
    uint32_t made[4];
    uint32_t extension = CALL(Path_GetExtension, made, name);
    CALL(String_AssignSub, ending, extension, 0, String_NoPosition);
    CALL(String_Tidy, made, 1);
    CALL(String_MakeLower, ending);

    if (!CALL(String_CompareCStr, ending, ADDR(Canvas_YgaExtension))) {   /* yga */
        uint32_t copy[4] = { name[0] & 0xff };
        guest_shift(-0x10);
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, name, 0, String_NoPosition);
        guest_shift(0x10);
        uint32_t error = CALL(Surface_LoadWithAlpha, self, copy[0], copy[1], copy[2], copy[3]);
        if (!error) {
            VCALL(self, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
            self->has_alpha = 1;
        }
        return release_and_return(ending, name, error);
    }

    if (self->wants_alpha) {
        CanvasRef picture;
        uint32_t error = read_picture(self, &picture, name, 1);
        if (!error) {
            CALL(Blit_DispatchByMode, self, &picture, 0, 0, 0, 0, 0);
            self->has_alpha = 1;
            CALL(Surface_ApplyKeyColor, self);
            CALL(CanvasRef_Destruct, &picture);
        }
        release_string(ending);
        release_string(name);
        return error;
    }

    if (FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 0x94) == 2) {
        CanvasRef picture;
        uint32_t error = read_picture(self, &picture, name, 0);
        if (error) return release_and_return(ending, name, error);
        CALL(Blit_DispatchByMode, self, &picture, 0, 0, 0, 0, 0);
        self->palette_picture = 1;
        CALL(CanvasRef_Destruct, &picture);
    } else {
        GameFile file;
        CALL(GameFile_Construct, &file);
        uint32_t error = CALL(GameFile_LoadInSearchPaths, &file, name) ? 1 : 0;
        if (!error) {
            uint32_t decoders = Surface_DecoderFactory;
            uint32_t decoder = CALL_THIS(VIRTUAL(decoders, 0), decoders);
            error = decode(self, decoder, &file);
            if (decoder) CALL_THIS(VIRTUAL(decoder, 0x18), decoder, 1);
        }
        CALL(GameFile_Destruct, &file);
        if (error) return release_and_return(ending, name, error);
    }

    self->has_alpha = 0;
    CALL(Surface_ApplyKeyColor, self);
    release_string(ending);
    release_string(name);
    return 0;
}

/* clears the alpha byte (offset 3 of each 32-bit pixel) in a rect of the surface when the format is 7 or 8 */
GAME_FN(0x4ab380, THISCALL, uint32_t, Surface_ClearAlphaRect, (Surface *self)) {
    uint32_t buf[4];
    uint32_t error = CALL(Surface_Lock, self);
    if (error != 0) {
        return error;
    }
    int32_t format = self->format;
    if (format == PIXELS_RGB32 || format == PIXELS_BGR32) {
        int32_t *rect = (int32_t *)CALL(Canvas_ClipRect, &self->ready, buf, 0);
        int32_t pitch = self->pitch;
        uint8_t *pixels = self->pixels;
        int32_t left = rect[0];
        int32_t top = rect[1];
        int32_t width = rect[2] - left;
        int32_t bottom = rect[3];
        int32_t rest = width & 7;
        int32_t whole = width >> 3;
        if (top < bottom) {
            uint8_t *row = pixels + top * pitch + left * 4;
            int32_t rows = bottom - top;
            do {
                uint8_t *p = row;
                if (whole > 0) {
                    int32_t count = whole;
                    do {
                        p[3] = 0; p[7] = 0; p[0xb] = 0; p[0xf] = 0;
                        p[0x13] = 0; p[0x17] = 0; p[0x1b] = 0; p[0x1f] = 0;
                        p += 0x20;
                        count--;
                    } while (count != 0);
                }
                if (rest > 0) {
                    uint8_t *q = p + 3;
                    int32_t count = rest;
                    do {
                        *q = 0;
                        q += 4;
                        count--;
                    } while (count != 0);
                }
                row += pitch;
                rows--;
            } while (rows != 0);
        }
    }
    return CALL(Surface_Unlock, self);
}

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

/* packs a 4-byte color (B,G,R,A) into a 16-bit value plus a 4-bit alpha byte */
GAME_FN(0x4ab950, THISCALL, uint32_t, Pixel16A_From32, (uint8_t *self, uint8_t *color)) {
    uint16_t pixel = (uint16_t)((((uint16_t)(color[2] & 0xf8) << 5) | (uint16_t)(color[1] & 0xfc)) << 3)
        | (uint16_t)(color[0] >> 3);
    FIELD(uint16_t, self, 0) = pixel;
    FIELD(uint8_t, self, 2) = (uint8_t)(color[3] >> 4);
    return (uint32_t)self;
}

/* returns the cached DC, fetching it from the DirectDraw object (vtable slot 0x44) if not yet loaded */
GAME_FN(0x4ab990, THISCALL, uint32_t, Surface_GetDC, (Surface *surface)) {
    uint32_t *ddraw;
    if (surface->dib != 0) {
        return surface->dc;
    }
    if (surface->dc != 0) {
        return 0;
    }
    ddraw = (uint32_t *)surface->ddraw;
    if (ddraw == NULL) {
        return 0;
    }
    if (CALL_STD(((uint32_t *)*ddraw)[0x44 / 4], ddraw, &surface->dc) != 0) {
        return 0;
    }
    return surface->dc;
}

/* lets go of the cached DC through the DirectDraw object (vtable slot 0x68); clears it only on success */
GAME_FN(0x4ab9d0, THISCALL, void, Surface_ReleaseDC, (Surface *surface)) {
    uint32_t *ddraw;
    uint32_t dc;
    if (surface->dib != 0) {
        return;
    }
    dc = surface->dc;
    if (dc == 0) {
        return;
    }
    ddraw = (uint32_t *)surface->ddraw;
    if (ddraw == NULL) {
        return;
    }
    if (CALL_STD(((uint32_t *)*ddraw)[0x68 / 4], ddraw, dc) == 0) {
        surface->dc = 0;
    }
}

/* allocates a surface's pixel buffer for the given width, height and format and marks it ready */
GAME_FN(0x4aba00, THISCALL, uint32_t, Surface_CreateBuffer,
        (Surface *surface, int32_t width, int32_t height, int32_t format))
{
    uint32_t rect[4];
    uint32_t header[11];
    uint32_t pixels = 0;
    uint32_t pitch = 0;
    uint32_t w;
    uint32_t screen_dc;
    int i;

    surface->width = width;
    surface->height = height;
    WIN32(SetRect, rect, 0, 0, width, height);

    switch (format) {
    case PIXELS_555:
        if (surface->use_dib == 0) {
            pixels = CALL(Mem_Alloc,
                (uint32_t)surface->height * (uint32_t)surface->width * 2u);
            pitch = (uint32_t)surface->width << 1;
        } else {
            for (i = 0; i < 11; i++) {
                header[i] = 0;
            }
            w = (uint32_t)surface->width;
            header[0] = 0x28;
            header[1] = w;
            FIELD(uint16_t, header, 0xc) = 1;
            header[2] = 0u - w;
            FIELD(uint16_t, header, 0xe) = 0x10;
            header[4] = 0;

            screen_dc = WIN32(GetDC, 0);
            surface->dib = WIN32(CreateDIBSection,
                screen_dc, header, 0, &width, 0, 0);
            WIN32(ReleaseDC, 0, screen_dc);
            if (surface->dib == 0) {
                return 1;
            }
            surface->dc = WIN32(CreateCompatibleDC, 0);
            WIN32(SelectObject, surface->dc, surface->dib);
            pitch = (uint32_t)surface->width << 1;
            pixels = (uint32_t)width;
        }
        break;

    case PIXELS_ALPHA565:
    case PIXELS_ALPHA555:
    case PIXELS_RGBA32:
    case PIXELS_BGRA32:
        pixels = CALL(Mem_Alloc,
            (uint32_t)surface->height * (uint32_t)surface->width * 4u);
        pitch = (uint32_t)surface->width << 2;
        break;

    default:
        return 1;
    }

    surface->pixels = (uint8_t *)pixels;
    surface->pitch = pitch;
    surface->clip_left = rect[0];
    surface->clip_top = rect[1];
    surface->clip_right = rect[2];
    surface->clip_bottom = rect[3];

    surface->ready = 1;
    surface->unknown_2c = 0;
    surface->has_alpha = (format >= PIXELS_ALPHA565);
    surface->format = format;
    surface->unknown_2c = (uint32_t)format;
    surface->owns_pixels = 1;
    CALL(Surface_FillRect, surface, 0);
    return 0;
}

/* makes the main surface, w by h: on the screen directly, or as a bitmap of the kind the settings ask for. 0 if it worked */
GAME_FN(0x4abc10, THISCALL, uint32_t, Surface_Create, (Surface *self, int w, int h, uint8_t bitmap, uint8_t direct))
{
    CALL_THIS(VIRTUAL(self, SURFACE_RELEASE), self);
    if (!w || !h) return 1;

    uint32_t kind = ((Display *)(uintptr_t)CALL(ThreadTable_GetDisplay))->primary.format;
    if (!bitmap) {
        if (kind == PIXELS_PALETTE && !direct) return CALL(Surface_CreateBuffer, self, w, h, 4);
        if (direct) self->direct_to_screen = 1;
        uint32_t desc[27] = { 0x6c, 7, h, w };  /* DDSURFACEDESC: size, CAPS|HEIGHT|WIDTH, height, width */
        desc[26] = self->system_memory ? 0x840 : 0x40;
        self->width = w;
        self->height = h;
        if (CALL_CDECL(0x4a8d80) == 24 && (desc[2] & 1)) desc[2]++;  /* 24-bit screens want an even height */
        Display *display = (Display *)(uintptr_t)CALL(ThreadTable_GetDisplay);
        if (!display->ddraw.com) return 1;
        if (CALL_STD(VIRTUAL(display->ddraw.com, 0x18), display->ddraw.com, desc, &self->ddraw, 0)) return 2;
        CALL(Surface_InitFromDirectDraw, self);
    } else {
        Display *display = (Display *)(uintptr_t)CALL(ThreadTable_GetDisplay);
        switch (display->primary.format) {
        case PIXELS_565:                    return CALL(Surface_CreateBuffer, self, w, h, PIXELS_ALPHA565);
        case PIXELS_PALETTE: case PIXELS_555: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_ALPHA555);
        case PIXELS_RGB24: case PIXELS_RGB32: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_RGBA32);
        case PIXELS_BGR24: case PIXELS_BGR32: return CALL(Surface_CreateBuffer, self, w, h, PIXELS_BGRA32);
        }
    }
    CALL(Surface_FillRect, self, 0);
    self->has_alpha = bitmap;
    return 0;
}

/* calls vtbl[0xd8], then vtbl[0xe0](width, height, keyed, 0); on failure calls Surface_ApplyKeyColor and Surface_SetFillColor(0) */
GAME_FN(0x4abdd0, THISCALL, uint32_t, Surface_CreateCleared, (Surface *self, uint32_t width, uint32_t height, uint32_t keyed)) {
    VCALL(self, SURFACE_RESET_KEY_COLOR);
    uint32_t use_key;
    if ((keyed & 0xff) == 0 && self->wants_alpha == 0) {
        use_key = 0;
    } else {
        use_key = 1;
    }
    uint32_t made = VCALL(self, SURFACE_CREATE, width, height, use_key, 0);
    ORIG_STACK(uint32_t, -20) = 0x4abe0a;
    if (made == 0) {
        CALL(Surface_ApplyKeyColor, self);
        CALL(Surface_SetFillColor, self, 0);
        ORIG_STACK(uint32_t, -8) = 0x4abe1e;
        return 0;
    }
    return made;
}

/* fills a DirectDraw surface description and asks the display's DirectDraw to create the primary surface in self, then records its size */
GAME_FN(0x4abe30, THISCALL, uint32_t, Surface_CreatePrimary, (Surface *self, char *flag, uint32_t width, uint32_t height)) {
    uint32_t desc[27];
    uint32_t *ddraw;
    uint32_t i;

    CALL_THIS(VIRTUAL(self, SURFACE_RELEASE), self);
    CALL_THIS(VIRTUAL(self, SURFACE_RESET_KEY_COLOR), self);
    ddraw = (uint32_t *)FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 8);
    if (ddraw == NULL) {
        return 1;
    }
    if ((uint8_t)CALL(Display_IsFullscreen, CALL(ThreadTable_GetDisplay)) == 0) {
        *flag = 0;
    }
    for (;;) {
        for (i = 0; i < 27; i++) desc[i] = 0;
        desc[0] = 0x6c;
        if (*flag != 0) {
            desc[1] = 0x21;
            desc[26] = 0x218;
            desc[5] = 1;
        } else {
            desc[1] = 1;
            desc[26] = 0x200;
        }
        if (CALL_STD(VIRTUAL(ddraw, 0x18), ddraw, desc, &self->ddraw, 0) == 0) {
            break;
        }
        if (*flag == 0) {
            return 1;
        }
        *flag = 0;
    }
    if (width != 0 && height != 0) {
        self->width = width;
        self->height = height;
    } else {
        CALL(Display_GetSize, CALL(ThreadTable_GetDisplay), &self->width, &self->height);
    }
    CALL(Surface_InitFromDirectDraw, self);
    if (self->format == PIXELS_PALETTE) {
        self->direct_to_screen = 1;
    }
    return 0;
}

/* runs two virtual hooks, then either attaches a fresh DirectDraw backbuffer to this Surface
 * or falls back to building a plain one from the primary's size */
GAME_FN(0x4abf40, THISCALL, uint32_t, Surface_CreateBackBuffer, (Surface *self, Surface *primary, char *direct_ok)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot1 = (uint32_t *)(frame + 0x10);
    uint32_t *slot2 = (uint32_t *)(frame + 0x14);
    uint32_t ddraw;
    uint32_t result;

    VCALL(self, SURFACE_RELEASE);
    VCALL(self, SURFACE_RESET_KEY_COLOR);
    result = CALL(ThreadTable_GetDisplay);
    if (FIELD(uint32_t, result, 8) == 0) {
        return 1;
    }
    primary = (Surface *)*slot1;
    direct_ok = (char *)*slot2;
    if (*direct_ok != '\0') {
        *slot2 = (self->system_memory != 0 ? 0x800u : 0u) + 4;
        ddraw = CALL(Surface_GetDirectDraw, primary);
        result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x30), ddraw, slot2, &self->ddraw);
        if (result == 0) {
            VCALL(primary, SURFACE_GET_SIZE, &self->width, &self->height);
            CALL(Surface_FillRect, self, 0);
            CALL(Surface_InitFromDirectDraw, self);
            return 0;
        }
        *direct_ok = '\0';
    }
    VCALL(primary, SURFACE_GET_SIZE, slot1, slot2);
    VCALL(self, SURFACE_CREATE, *slot1, *slot2, 0, 0);
    return 0;
}

/* locks the DirectDraw surface (retrying while lost), caches pointer/pitch/rect, then unlocks it */
GAME_FN(0x4ac000, THISCALL, uint32_t, Surface_InitFromDirectDraw, (Surface *self)) {
    uint32_t desc[27];  /* a DDSURFACEDESC, dwSize first */
    uint32_t rect[4];
    uint32_t ddraw;
    uint32_t result;
    int i;

    ddraw = CALL(Surface_GetDirectDraw, self);
    self->format = CALL(Surface_GetPixelFormatType, ddraw);

    for (i = 1; i < 27; i++) desc[i] = 0;
    desc[0] = 0x6c;

    ddraw = CALL(Surface_GetDirectDraw, self);
    result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x64), ddraw, 0, desc, 0, 0);
    while (result == 0x8876021c) {
        ddraw = CALL(Surface_GetDirectDraw, self);
        result = CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x64), ddraw, 0, desc, 0, 0);
    }
    if (result != 0) {
        self->ready = 0;
        return 1;
    }

    WIN32(SetRect, rect, 0, 0, self->width, self->height);

    self->pixels = (uint8_t *)desc[9];
    self->pitch = desc[4];
    self->ready = 1;
    self->clip_left = rect[0];
    self->unknown_2c = 0;
    self->clip_top = rect[1];
    self->clip_right = rect[2];
    self->clip_bottom = rect[3];

    ddraw = CALL(Surface_GetDirectDraw, self);
    CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 0x80), ddraw, 0);
    return 0;
}

/* returns the DirectDraw object this surface was created from */
GAME_FN(0x4ac0f0, THISCALL, uint32_t, Surface_GetDirectDraw, (Surface *self)) {
    return self->ddraw;
}

/* chooses whether the surface lives in system memory */
GAME_FN(0x4ac100, THISCALL, uint32_t, Surface_SetSystemMemory, (Surface *self, uint8_t value)) {
    self->system_memory = value;
    return 0;
}

/* applies the color key, from screen coordinates or from an RGB value, depending on how it was given */
GAME_FN(0x4ac110, THISCALL, uint32_t, Surface_ApplyKeyColor, (Surface *self)) {
    if (self->key_from_pixel != 0) {
        VCALL(self, SURFACE_SET_KEY_FROM_PIXEL, self->key_x, self->key_y);
        return 0;
    }
    VCALL(self, SURFACE_SET_KEY_COLOR, self->key_rgb);
    return 0;
}

/* converts the key color to this surface's pixel format and stores the pixel */
GAME_FN(0x4ac140, THISCALL, uint32_t, Surface_SetKeyColor, (Surface *self, uint32_t color)) {
    uint32_t pixel;

    self->key_from_pixel = 0;
    self->key_rgb = color;
    pixel = CALL(Surface_PackColor, self, color);
    if (pixel == 0xffffffff) {
        return 0xffffffff;
    }
    self->key_pixel = pixel;
    return 0;
}

/* remembers the chosen pixel, samples it and caches it in this surface's own pixel format */
GAME_FN(0x4ac170, THISCALL, uint32_t, Surface_SetKeyFromPixel, (Surface *self, uint32_t x, uint32_t y)) {
    self->key_y = y;
    self->key_from_pixel = 1;
    self->key_x = x;

    uint32_t pixel = CALL(Surface_GetPixel, self, x, y);
    pixel = CALL(Surface_PackColor, self, pixel);

    if (pixel == 0xffffffff) {
        return 0xffffffff;
    }
    self->key_pixel = pixel;
    return 0;
}

/* remembers a fill color in RGB and as this surface's pixel format */
GAME_FN(0x4ac1b0, THISCALL, uint32_t, Surface_SetFillColor, (Surface *self, uint32_t rgb)) {
    if (self->ddraw == 0) {
        return 0xffffffff;
    }
    self->fill_rgb = rgb;
    uint32_t pixel = CALL(Surface_PackColor, self, rgb);
    self->fill_pixel = pixel;
    return pixel == 0xffffffff;
}

GAME_FN(0x4ac1f0, THISCALL, uint32_t, Surface_GetFillColor, (Surface *self)) {
    return self->fill_pixel;
}

/* Locks the DirectDraw surface (retrying while surface is lost) and caches lpSurface and lPitch */
GAME_FN(0x4ac200, THISCALL, uint32_t, Surface_Lock, (Surface *self)) {
    uint32_t desc[27];      /* DDSURFACEDESC as ddraw wants it: dwSize, then lPitch at [4] and lpSurface at [9] */
    uint32_t ddraw;
    uint32_t vtable;
    uint32_t result;
    int i;

    if (self->ready != 0 && self->system_memory != 0) {
        return 0;
    }
    if (CALL(Surface_GetDirectDraw, self) == 0) {
        return 1;
    }
    for (i = 1; i < 27; i++) {
        desc[i] = 0;
    }
    desc[0] = 0x6c;
    ddraw = CALL(Surface_GetDirectDraw, self);
    vtable = *(uint32_t *)ddraw;
    result = CALL_STD(*(uint32_t *)(vtable + 0x64), ddraw, 0, desc, 0, 0);
    while (result == 0x8876021c) {
        ddraw = CALL(Surface_GetDirectDraw, self);
        vtable = *(uint32_t *)ddraw;
        result = CALL_STD(*(uint32_t *)(vtable + 0x64), ddraw, 0, desc, 0, 0);
    }
    if (result != 0) {
        return 1;
    }
    self->locked = 1;
    self->pixels = (uint8_t *)desc[9];
    self->pitch = desc[4];
    return 0;
}

GAME_FN(0x4ac2b0, THISCALL, uint32_t, Surface_Unlock, (Surface *self)) {
    if (self->locked) {
        self->locked = 0;
        uint32_t obj = CALL(Surface_GetDirectDraw, self);
        CALL_STD(*(uint32_t *)(*(uint32_t *)obj + 0x80), obj, 0);
    }
    return 0;
}
