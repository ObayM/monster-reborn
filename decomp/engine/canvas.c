/* Software picture: create, load, clip, pixels */
#include "../types/canvas.h"
#include "../types/dib.h"
#include "../types/game_file.h"
#include "../pixels.h"

/* creates the surface; if creation returns 0, fills the whole surface with color -1 */
GAME_FN(0x496a80, THISCALL, uint32_t, Canvas_CreateCleared, (Canvas *self, int32_t width, int32_t height)) {
    uint32_t result = CALL(Canvas_Create, self, width, height);
    if (result == 0) {
        result = CALL(Canvas_FillRect, self, (int32_t)-1, 0);
    }
    return result;
}

/* Allocates/creates the pixel buffer (DIB section or heap) for a bitmap surface and sets up its row table and rect info */
GAME_FN(0x496ab0, THISCALL, uint32_t, Canvas_Create, (Canvas *self, int32_t width, int32_t height)) {
    uint32_t bmi[11];
    uint32_t hdc, dc;
    uint32_t i, row;
    uint32_t *rect;
    uint32_t *locked;
    int32_t k;

    CALL(Canvas_Release, self);
    if (!(width > 0) || !(height > 0)) {
        return 1;
    }

    for (k = 0; k < 11; k++) {
        bmi[k] = 0;
    }
    if (self->use_dib != 0) {
        bmi[0] = 0x28;
        bmi[1] = (uint32_t)width;
        bmi[2] = (uint32_t)(-height);
        bmi[3] = 0x00200001;    /* 1 plane, 32 bits per pixel */
        bmi[4] = 0;
        hdc = WIN32(GetDC, 0);
        self->bitmap = WIN32(CreateDIBSection, hdc, (uint32_t)bmi, 0, (uint32_t)&self->pixels, 0, 0);
        WIN32(ReleaseDC, 0, hdc);
        if (self->bitmap == 0) {
            return 1;
        }
        dc = WIN32(CreateCompatibleDC, 0);
        self->dc = dc;
        WIN32(SelectObject, dc, self->bitmap);
    } else {
        row = CALL(Mem_Alloc, (uint32_t)(width * height * 4 + 7));
        self->memory = (void *)row;
        self->pixels = (uint32_t *)((row + 7) & 0xfffffff8u);
    }

    rect = (uint32_t *)&self->clip_left;
    WIN32(SetRect, (uint32_t)rect, 0, 0, (uint32_t)width, (uint32_t)height);
    self->pitch = self->clip_right << 2;
    CALL(AutoArray_Allocate, (uint8_t *)&self->rows, height);

    row = (uint32_t)self->pixels;
    for (i = 0; (int32_t)i < height; i++) {
        ((uint32_t *)self->rows.data)[i] = row;
        row += self->pitch;
    }

    self->locked_pixels = self->pixels;
    self->locked_pitch = self->pitch;

    locked = (uint32_t *)self->locked_rect;
    locked[0] = rect[0];
    locked[1] = rect[1];
    locked[2] = rect[2];
    int32_t clip_bottom = rect[3];
    self->ready = 1;
    self->unknown_4c = 0;
    locked[3] = clip_bottom;
    return 0;
}

GAME_FN(0x496c00, THISCALL, uint32_t, Canvas_GetBounds, (Canvas *self)) {
    return (uint32_t)(uintptr_t)&self->clip_left;
}

/* clamps a rect (or the canvas's own rect when NULL) against the canvas's bounds, writes the result to out */
GAME_FN(0x496c10, THISCALL, int32_t *, Canvas_ClipRect, (Canvas *self, int32_t *out, int32_t *in)) {
    if (in == NULL) in = &self->clip_left;
    int32_t left = in[0];
    int32_t top = in[1];
    int32_t right = in[2];
    int32_t bottom = in[3];
    if (self->clip_left > left) left = self->clip_left;
    if (self->clip_right < right) right = self->clip_right;
    if (self->clip_top > top) top = self->clip_top;
    if (self->clip_bottom < bottom) bottom = self->clip_bottom;
    out[0] = left;
    out[1] = top;
    out[2] = right;
    out[3] = bottom;
    return out;
}

GAME_FN(0x496c80, THISCALL, void, Canvas_SetUseDib, (Canvas *self, uint8_t value)) {
    self->use_dib = value;
}

GAME_FN(0x496c90, THISCALL, uint32_t, Canvas_GetDC, (Canvas *self)) {
    return self->dc;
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

/* Packed image, DIB or bitmap file depending on the name and mode. */
GAME_FN(0x496ca0, THISCALL, uint32_t, Canvas_Load, (Canvas *self, uint32_t path_alloc, uint32_t path_text, uint32_t path_length, uint32_t path_room, uint32_t flag)) {
    /* the string arguments, in the four words they are passed as */
    uint32_t path[4];
    uint32_t extension[4];
    uint32_t copy[4];
    uint32_t scratch[5];
    Dib dib;
    uint32_t dims[2];
    uint32_t loaded;
    uint32_t result;

    path[0] = path_alloc; path[1] = path_text; path[2] = path_length; path[3] = path_room;

    CALL(Canvas_Release, self);
    extension[0] = 0; extension[1] = 0; extension[2] = 0; extension[3] = 0;
    *(uint8_t *)&extension[0] = (uint8_t)flag;
    CALL(String_Tidy, extension, 0);
    result = CALL(Path_GetExtension, scratch, path);
    CALL(String_AssignSub, extension, result, 0, String_NoPosition);
    CALL(String_Tidy, scratch, 1);
    CALL(String_MakeLower, extension);

    const char *packed = (const char *)ADDR(Canvas_YgaExtension);
    uint32_t packed_length = 0;
    while (packed[packed_length] != 0) packed_length++;

    if (CALL(String_CompareSub, extension, 0, extension[2], ADDR(Canvas_YgaExtension), packed_length) == 0) {
        copy[0] = (uint8_t)path[0]; copy[1] = 0; copy[2] = 0; copy[3] = 0;
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, (uint32_t)path, 0, String_NoPosition);
        loaded = CALL(Canvas_LoadPacked, self, copy[0], copy[1], copy[2], copy[3]);
        if (loaded == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            self->loaded = 1;
            self->has_alpha = 1;
        }
        goto cleanup;
    }

    if (self->use_dib != 0) {
        copy[0] = (uint8_t)path[0]; copy[1] = 0; copy[2] = 0; copy[3] = 0;
        CALL(String_Tidy, copy, 0);
        CALL(String_AssignSub, copy, (uint32_t)path, 0, String_NoPosition);
        loaded = CALL(Canvas_LoadIntoDib, self, copy[0], copy[1], copy[2], copy[3]);
        if (loaded == 0) {
            CALL(Canvas_SetKeyFromPixel, self, 0, 0);
            if ((uint8_t)flag != 0) {
                uint32_t screen = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
                uint32_t dc = CALL(Canvas_GetDC, self);
                if (CALL(Stub_ReturnZero, screen, dc) == 0) {
                    uint32_t display = CALL(ThreadTable_GetCanvasDisplay);
                    CALL(Display_TestScreenDC, display);
                }
            }
            self->loaded = 1;
        }
        goto cleanup;
    }

    CALL(Dib_Construct, &dib);
    copy[0] = 0; copy[1] = 0; copy[2] = 0; copy[3] = 0;
    CALL(String_CopyConstruct, copy, (uint32_t)path);
    result = CALL(Dib_Load, &dib, copy[0], copy[1], copy[2], copy[3], 0x20);
    if (result != 0) {
        CALL(Dib_Destruct, &dib);
            CALL(String_Tidy, extension, 1);
        CALL(String_Tidy, path, 1);
        return 1;
    }
    result = CALL(Dib_GetSize, &dib, (uint32_t)&dims[0], (uint32_t)&dims[1]);
    if (result != 0) {
        CALL(Dib_Destruct, &dib);
        CALL(String_Tidy, extension, 1);
        CALL(String_Tidy, path, 1);
        return 2;
    }
    CALL(Canvas_Create, self, dims[0], dims[1]);
    if (dib.dc == 0) {
        CALL(Dib_Destruct, &dib);
        release_text(extension[1]);
        extension[1] = 0; extension[2] = 0; extension[3] = 0;
        release_text(path[1]);
        return 3;
    }
    if ((uint8_t)flag != 0) {
        uint32_t screen = CALL(ThreadTable_GetCanvasDisplay) + 0x64;
        uint32_t dc = CALL(Canvas_GetDC, self);
        if (CALL(Stub_ReturnZero, screen, dc) == 0) {
            uint32_t display = CALL(ThreadTable_GetCanvasDisplay);
            CALL(Display_TestScreenDC, display);
        }
    }
    {
        uint32_t *dst = (uint32_t *)CALL(Canvas_GetPixels, self);
        uint32_t *src = (uint32_t *)dib.bits;
        uint32_t count = (dims[0] * dims[1]) & 0x3fffffff;
        for (uint32_t i = 0; i < count; i++)
            dst[i] = src[i];
    }
    CALL(Canvas_ClearAlpha, self);
    self->loaded = 1;
    CALL(Canvas_SetKeyFromPixel, self, 0, 0);
    CALL(Dib_Destruct, &dib);
    release_text(extension[1]);
    extension[1] = 0; extension[2] = 0; extension[3] = 0;
    release_text(path[1]);
    return 0;

cleanup:
    CALL(String_Tidy, extension, 1);
    CALL(String_Tidy, path, 1);
    return loaded;
}

/* Text_Release, as a function of its own */
static void loadIntoDib_release_text(uint8_t *text) {
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
}

/* lets go of the decoder and closes the file */
static void close_decoder(GameFile *file, uint32_t decoder) {
    if (decoder != 0)
        VCALL(decoder, 0x18, 1);
    CALL(GameFile_Destruct, file);
}

/* the same, and the name that came by value goes away too */
static uint32_t give_up(GameFile *file, uint32_t decoder, String *name, uint32_t code) {
    close_decoder(file, decoder);
    CALL(String_Tidy, name, 1);
    return code;
}

/* Loads a picture file into the canvas. 0 when that worked, else 1 to 4 for the step that failed (0 also when
 * the fourth method of the decoder returns 0). The four words after self are a String passed by value. */
GAME_FN(0x497080, THISCALL, uint32_t, Canvas_LoadIntoDib,
        (Canvas *self, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    _Alignas(16) GameFile file;

    CALL(GameFile_Construct, &file);
    CALL(GameFile_LoadInSearchPaths, &file, STACK_ARGS(String, 0));

    uint32_t factory = Surface_DecoderFactory;
    uint32_t decoder = VCALL(factory, 0);

    if (VCALL(decoder, 0, &file) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 1);

    uint32_t width, height;
    if (VCALL(decoder, 4, &width, &height) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 2);

    if (CALL(Canvas_Create, self, width, height) != 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 3);

    uint32_t vtable = FIELD(uint32_t, decoder, 0);
    uint32_t bounds = CALL(Canvas_GetBounds, self);
    uint32_t pitch = FIELD(uint32_t, bounds, 8) << 2;
    uint32_t pixels = CALL(Canvas_GetPixels, self);
    if (CALL_THIS(FIELD(uint32_t, vtable, 0xc), decoder, pixels, pitch) == 0)
        return give_up(&file, decoder, STACK_ARGS(String, 0), 0);

    vtable = FIELD(uint32_t, decoder, 0);
    uint32_t dc = CALL(Canvas_GetDC, self);
    if (CALL_THIS(FIELD(uint32_t, vtable, 8), decoder, dc) != 0) {
        close_decoder(&file, decoder);
        loadIntoDib_release_text(name_text);
        return 4;
    }

    CALL(Canvas_ClearAlpha, self);
    close_decoder(&file, decoder);
    loadIntoDib_release_text(name_text);
    return 0;
}

/* Masks every pixel of the canvas down to 24 bits, clearing the alpha byte. */
GAME_FN(0x497310, THISCALL, uint32_t, Canvas_ClearAlpha, (Canvas *self)) {
    uint32_t *pixels = (uint32_t *)CALL(Canvas_GetPixels, self);

    /* the bounds are fetched twice; the pixel count is the bottom field of the first times the right field of the second */
    uint32_t height_bounds = CALL(Canvas_GetBounds, self);
    uint32_t width_bounds = CALL(Canvas_GetBounds, self);
    uint32_t count = *(uint32_t *)(height_bounds + 0xc) * *(uint32_t *)(width_bounds + 0x8);

    while (count != 0) {
        *pixels &= 0x00ffffff;
        pixels++;
        count--;
    }
    return 0;
}

/* lets go of the caller's copy of the file name string */
static void ReleaseNameText(uint8_t *text) {
    if (text) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = (uint8_t)(users - 1);
        }
    }
}

/* Raw or LZSS packed pixels. */
GAME_FN(0x497360, THISCALL, uint32_t, Canvas_LoadPacked,
        (uint32_t this_, uint32_t name_alloc, uint8_t *name_text, uint32_t name_length, uint32_t name_room)) {
    uint32_t workspace[0x3510];
    uint32_t *data;
    uint8_t *source;
    uint8_t *target;
    uint32_t length, i;
    uint32_t pixels;

    CALL(GameFile_Construct, workspace);
    if (CALL(GameFile_LoadInSearchPaths, workspace, STACK_ARGS(uint32_t, 0)) != 0) {
        CALL(GameFile_Destruct, workspace);
        ReleaseNameText(name_text);
        return 1;
    }
    data = (uint32_t *)CALL(GameFile_GetData, workspace);
    if (CALL(Canvas_Create, this_, data[1], data[2]) != 0) {
        CALL(GameFile_Destruct, workspace);
        ReleaseNameText(name_text);
        return 2;
    }
    if (data[3] == 0) {
        length = data[4];
        source = (uint8_t *)data + 0x18;
        target = (uint8_t *)CALL(Canvas_GetPixels, this_);
        for (i = length >> 2; i != 0; i--) {
            *(uint32_t *)target = *(uint32_t *)source;
            source += 4;
            target += 4;
        }
        for (i = length & 3; i != 0; i--) {
            *target++ = *source++;
        }
    } else {
        pixels = CALL(Canvas_GetPixels, this_);
        if (CALL(Lzss_Decompress, (uint8_t *)workspace + 0x30, (uint8_t *)data + 0x18, &pixels, data[4], 0) != 0) {
            CALL(GameFile_Destruct, workspace);
            ReleaseNameText(name_text);
            return 3;
        }
    }
    CALL(GameFile_Destruct, workspace);
    ReleaseNameText(name_text);
    return 0;
}

/* releases the GDI DC/bitmap and owned buffers, then clears the state fields */
GAME_FN(0x497550, THISCALL, void, Canvas_Release, (Canvas *self)) {
    if (self->dc != 0) {
        WIN32(DeleteDC, self->dc);
        self->dc = 0;
    }
    if (self->bitmap != 0) {
        WIN32(DeleteObject, self->bitmap);
        self->bitmap = 0;
        self->memory = 0;
    } else if (self->memory != 0) {
        CALL(Mem_Free, self->memory);
        self->memory = 0;
    }
    self->pixels = NULL;
    if (self->rows.data != 0 && self->rows.owns != 0) {
        CALL(Mem_Free, self->rows.data);
        self->rows.owns = 0;
    }
    self->rows.data = 0;
    self->loaded = 0;
    self->has_alpha = 0;
    self->ready = 0;
    self->clip_left = 0;
    self->clip_top = 0;
    self->clip_right = 0;
    self->clip_bottom = 0;
}

/* whether the canvas has been loaded */
GAME_FN(0x4975d0, THISCALL, uint8_t, Canvas_IsLoaded, (Canvas *self)) {
    return self->loaded;
}

/* fills a 32-bit pixel buffer (or a sub-rectangle of it) with a color; returns 1 if there is no buffer */
GAME_FN(0x4975e0, THISCALL, uint32_t, Canvas_FillRect, (Canvas *self, int32_t color, int32_t *rect)) {
    uint32_t *pixels = self->pixels;
    if (pixels == NULL) {
        return 1;
    }
    if (color == -1) {
        color = self->fill_color;
    }
    if (rect == NULL) {
        uint32_t count = (uint32_t)(self->clip_bottom * self->clip_right);
        uint32_t *p = pixels;
        while (count != 0) {
            *p++ = (uint32_t)color;
            count--;
        }
        return 0;
    }
    int32_t y0 = rect[1];
    int32_t y1 = rect[3];
    int32_t x0 = rect[0];
    uint32_t width = (uint32_t)(rect[2] - x0);
    uint8_t *row = (uint8_t *)pixels + (uint32_t)((self->clip_right * y0 + x0) * 4);
    if (y0 < y1) {
        int32_t rows = y1 - y0;
        do {
            uint32_t *p = (uint32_t *)row;
            uint32_t count = width;
            while (count != 0) {
                *p++ = (uint32_t)color;
                count--;
            }
            row += self->pitch;
            rows--;
        } while (rows != 0);
    }
    return 0;
}

/* packs three parts into the key color, each part overwrites the low bits of the ones before it */
GAME_FN(0x497690, THISCALL, uint32_t, Canvas_SetKeyColor, (Canvas *self, uint32_t part1, uint32_t part2, uint32_t part3)) {
    uint32_t value = ((part1 & 0xff) << 8) | (part2 & 0xffff);
    value = (value << 8) | (part3 & 0xffffff);
    self->key_color = value;
    return 0;
}

/* bounds-check (x,y) against the clip rect; on success store the pixel color (24 bits) as key color and return 0, else 1 */
GAME_FN(0x4976c0, THISCALL, uint32_t, Canvas_SetKeyFromPixel, (Canvas *self, int32_t x, int32_t y)) {
    if (x < self->clip_left || x >= self->clip_right || y < self->clip_top || y >= self->clip_bottom) {
        return 1;
    }
    uint32_t color = CALL(Canvas_GetPixel, self, x, y);
    self->key_color = color & 0xffffff;
    return 0;
}

GAME_FN(0x497710, THISCALL, uint32_t, Canvas_GetKeyColor, (Canvas *self)) {
    return self->key_color;
}

/* The alpha byte, or 0 or 0xff by the key color. */
GAME_FN(0x497720, THISCALL, uint32_t, Canvas_GetOpacity, (Canvas *self, int32_t x, int32_t y)) {
    if ((uint8_t)VCALL(self, CANVAS_HAS_ALPHA) != 0) {
        return CALL(Canvas_GetPixel, self, x, y) >> 0x18;
    }
    if (x < 0 || y < 0 || x >= self->clip_right || y >= self->clip_bottom) {
        return 0;
    }
    uint32_t cell = CALL(Canvas_GetPixel, self, x, y);
    return cell != CALL(Canvas_GetKeyColor, self) ? 0xff : 0;
}

/* returns the pixel at (x, y), or 0 if out of bounds */
GAME_FN(0x497790, THISCALL, uint32_t, Canvas_GetPixel, (Canvas *canvas, int32_t x, int32_t y)) {
    int32_t width = canvas->clip_right;
    int32_t height = canvas->clip_bottom;
    if (x < 0 || y < 0 || x >= width || y >= height) {
        return 0;
    }
    return canvas->pixels[width * y + x];
}

/* writes the size to out params, or zeros if there are no pixels */
GAME_FN(0x4977d0, THISCALL, void, Canvas_GetSize, (Canvas *canvas, uint32_t *out_width, uint32_t *out_height)) {
    if (canvas->pixels == 0) {
        *out_height = 0;
        *out_width = 0;
        return;
    }
    *out_width = (uint32_t)canvas->clip_right;
    *out_height = (uint32_t)canvas->clip_bottom;
}

GAME_FN(0x497810, THISCALL, uint32_t, Canvas_GetPixels, (Canvas *canvas)) {
    return (uint32_t)canvas->pixels;
}

/* constructor: sets vtables and zeroes fields */
GAME_FN(0x497820, THISCALL, void *, Canvas_Construct, (Canvas *canvas)) {
    canvas->rows.vtbl = ADDR(OwnedArray_RowsVtable);
    canvas->rows.data = 0;
    canvas->rows.owns = 0;
    canvas->ready = 0;
    canvas->unknown_48 = 0;
    canvas->locked_pixels = 0;
    canvas->unknown_4c = 0;
    canvas->vtbl = ADDR(Canvas_BaseVtable);
    canvas->memory = 0;
    canvas->pixels = 0;
    canvas->bitmap = 0;
    canvas->use_dib = 0;
    canvas->dc = 0;
    canvas->key_color = 0;
    canvas->loaded = 0;
    canvas->fill_color = 0;
    canvas->has_alpha = 0;
    canvas->clip_left = 0;
    canvas->clip_top = 0;
    canvas->clip_right = 0;
    canvas->clip_bottom = 0;
    return canvas;
}

GAME_DELETE(0x497870, Canvas_Delete, Canvas_Destruct)

/* destructor: resets vtables, calls base cleanup, frees the row buffer if owned */
GAME_FN(0x497890, THISCALL, void, Canvas_Destruct, (Canvas *canvas)) {
    canvas->vtbl = ADDR(Canvas_BaseVtable);
    CALL(Canvas_Release, canvas);
    canvas->rows.vtbl = ADDR(OwnedArray_RowsVtable);
    if (canvas->rows.data != 0 && canvas->rows.owns != 0) {
        CALL(Mem_Free, canvas->rows.data);
        canvas->rows.owns = 0;
    }
    canvas->rows.data = 0;
}

/* Sets up the clipped source and target rectangles and the stretch steps. */
GAME_FN(0x4978d0, THISCALL, uint32_t, Canvas_ClipBlit,
        (Canvas *self, CanvasRef *source, uint32_t dst_x, uint32_t dst_y,
         uint32_t *src_rect, uint32_t *dst_size, uint32_t *clip_rect))
{
    if (src_rect == NULL) {
        uint32_t *src = (uint32_t *)((uint8_t *)source->canvas + 0xc);
        self->src_left = src[0];
        self->src_top = src[1];
        self->src_right = src[2];
        self->src_bottom = src[3];
    } else {
        self->src_left = src_rect[0];
        self->src_top = src_rect[1];
        self->src_right = src_rect[2];
        self->src_bottom = src_rect[3];
    }

    uint32_t *clip = (clip_rect != NULL) ? clip_rect : (uint32_t *)&self->clip_left;
    uint32_t delta;

    {
        uint32_t bound = self->clip_left;
        delta = clip[0] - bound;
        if ((int32_t)delta < 0) clip[0] = bound;
    }
    {
        uint32_t bound = self->clip_top;
        delta = clip[1] - bound;
        if ((int32_t)delta < 0) clip[1] = bound;
    }
    {
        uint32_t bound = self->clip_right;
        delta = clip[2] - bound;
        if ((int32_t)delta > 0) clip[2] = bound;
    }
    {
        uint32_t bound = self->clip_bottom;
        delta = clip[3] - bound;
        if ((int32_t)delta > 0) clip[3] = bound;
    }

    if (dst_size == NULL ||
        (dst_size[0] == (uint32_t)(self->src_right - self->src_left) &&
         dst_size[1] == (uint32_t)(self->src_bottom - self->src_top))) {
        uint32_t width = self->src_right - self->src_left;
        uint32_t height = self->src_bottom - self->src_top;

        self->unscaled = 1;
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, dst_x + width, dst_y + height);

        delta = clip[0] - dst_x;
        if ((int32_t)delta > 0) {
            self->src_left += delta;
            self->dst_left = clip[0];
        }

        delta = clip[1] - dst_y;
        if ((int32_t)delta > 0) {
            self->src_top += delta;
            self->dst_top = clip[1];
        }

        delta = (width - clip[2]) + dst_x;
        if ((int32_t)delta > 0) {
            self->src_right -= delta;
            self->dst_right = clip[2];
        }

        delta = (height - clip[3]) + dst_y;
        if ((int32_t)delta > 0) {
            self->src_bottom -= delta;
            self->dst_bottom = clip[3];
        }

        if (self->src_left >= self->src_right) return 1;
        if (self->src_top >= self->src_bottom) return 1;
        return 0;
    } else {
        uint32_t bottom = dst_y + dst_size[1];
        uint32_t right = dst_x + dst_size[0];

        self->unscaled = 0;
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right, bottom);

        uint32_t dst_left = self->dst_left;
        uint32_t dst_right = self->dst_right;
        uint32_t dst_top = self->dst_top;
        uint32_t src_right = self->src_right;
        uint32_t src_top = self->src_top;
        uint32_t neg_width = dst_left - dst_right;
        uint32_t dst_bottom = self->dst_bottom;

        self->x_error = neg_width;
        uint32_t neg_height = dst_top - dst_bottom;
        uint32_t src_left = self->src_left;

        self->y_error = neg_height;
        src_right -= src_left;
        uint32_t src_bottom = self->src_bottom;

        self->x_add = src_right;
        uint32_t src_height = src_bottom - src_top;

        self->y_add = src_height;
        uint32_t x_wrap = 0 - neg_width;
        uint32_t y_wrap = 0 - neg_height;

        self->x_wrap = x_wrap;
        self->y_wrap = y_wrap;

        if (x_wrap == 0) return 1;
        if (y_wrap == 0) return 1;

        delta = clip[0] - dst_left;
        if ((int32_t)delta > 0) {
            uint32_t error = neg_width + src_right * delta;
            self->x_error = error;
            if ((int32_t)error > 0) {
                int32_t whole = (int32_t)error / (int32_t)x_wrap;
                uint32_t step = (uint32_t)whole + 1;
                uint32_t scaled = x_wrap * step;
                uint32_t new_left = src_left + step;
                uint32_t rest = self->x_error - scaled;
                self->src_left = new_left;
                self->x_error = rest;
            }
            self->dst_left = clip[0];
        }

        delta = clip[1] - self->dst_top;
        if ((int32_t)delta > 0) {
            uint32_t error = src_height * delta + neg_height;
            self->y_error = error;
            if ((int32_t)error > 0) {
                int32_t whole = (int32_t)error / (int32_t)y_wrap;
                uint32_t step = (uint32_t)whole + 1;
                uint32_t scaled = y_wrap * step;
                uint32_t new_top = self->src_top + step;
                uint32_t rest = self->y_error - scaled;
                self->src_top = new_top;
                self->y_error = rest;
            }
            self->dst_top = clip[1];
        }

        {
            uint32_t edge = clip[2];
            if ((int32_t)(dst_right - edge) > 0)
                self->dst_right = edge;
        }
        {
            uint32_t edge = clip[3];
            if ((int32_t)(dst_bottom - edge) > 0)
                self->dst_bottom = edge;
        }

        if (self->src_left >= self->src_right) return 1;
        if (self->src_top >= self->src_bottom) return 1;
        if (self->dst_left >= self->dst_right) return 1;
        if (self->dst_top >= self->dst_bottom) return 1;

        {
            uint32_t x_total = self->x_add;
            uint32_t wrap = self->x_wrap;
            int32_t whole = (int32_t)x_total / (int32_t)wrap;
            self->x_step = whole;
            uint32_t rest = x_total - wrap * (uint32_t)whole;

            uint32_t y_wrap = self->y_wrap;
            self->x_add = rest;

            uint32_t y_total = self->y_add;
            int32_t y_whole = (int32_t)y_total / (int32_t)y_wrap;
            self->y_step = y_whole;
            rest = y_total - y_wrap * (uint32_t)y_whole;

            uint32_t y_error = self->y_error;
            self->y_add = rest;

            uint32_t x_error = self->x_error;
            x_error -= 1;
            y_error -= 1;
            self->x_error = x_error;
            self->y_error = y_error;
        }

        return 0;
    }
}

/* 32-bit arithmetic that wraps around the way the x86 does it */
static int32_t wrap_add(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a + (uint32_t)b);
}

static int32_t wrap_sub(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a - (uint32_t)b);
}

static int32_t wrap_mul(int32_t a, int32_t b) {
    return (int32_t)((uint32_t)a * (uint32_t)b);
}

static int32_t wrap_neg(int32_t a) {
    return (int32_t)(0u - (uint32_t)a);
}

static int32_t wrap_shl1(int32_t a) {
    return (int32_t)((uint32_t)a << 1);
}

/* Same for the left to right mirrored blitters. */
GAME_FN(0x497c60, THISCALL, uint32_t, Canvas_ClipFlipBlit,
        (Canvas *self, CanvasRef *src_ref, int32_t dst_x, int32_t dst_y,
         int32_t *src_rect, int32_t *dst_size, int32_t *clip))
{
    int unscaled;

    if (src_rect == NULL) {
        Canvas *src = src_ref->canvas;
        self->src_left = src->clip_left;
        self->src_top = src->clip_top;
        self->src_right = src->clip_right;
        self->src_bottom = src->clip_bottom;
    }
    else {
        self->src_left = src_rect[0];
        self->src_top = src_rect[1];
        self->src_right = src_rect[2];
        self->src_bottom = src_rect[3];
        if (self->src_left > self->src_right)
            return 1;
    }

    int32_t *bounds = clip;
    if (bounds == NULL)
        bounds = &self->clip_left;

    int32_t bound;
    bound = self->clip_left;
    if (wrap_sub(bounds[0], bound) < 0)
        bounds[0] = bound;
    bound = self->clip_top;
    if (wrap_sub(bounds[1], bound) < 0)
        bounds[1] = bound;
    bound = self->clip_right;
    if (wrap_sub(bounds[2], bound) > 0)
        bounds[2] = bound;
    bound = self->clip_bottom;
    if (wrap_sub(bounds[3], bound) > 0)
        bounds[3] = bound;

    if (dst_size == NULL) {
        unscaled = 1;
    }
    else {
        int32_t dst_width = wrap_sub(self->src_right, self->src_left);
        if (dst_size[0] != dst_width) {
            unscaled = 0;
        }
        else {
            int32_t dst_height = wrap_sub(self->src_bottom, self->src_top);
            unscaled = (dst_size[1] == dst_height);
        }
    }

    if (unscaled) {
        int32_t src_right = self->src_right;
        int32_t src_left = self->src_left;
        int32_t src_bottom = self->src_bottom;
        int32_t src_top = self->src_top;
        int32_t src_width = wrap_sub(src_right, src_left);
        int32_t src_height = wrap_sub(src_bottom, src_top);

        self->unscaled = 1;
        int32_t bottom_arg = wrap_add(src_height, dst_y);
        int32_t right_arg = wrap_add(dst_x, src_width);
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right_arg, bottom_arg);

        int32_t cut = wrap_sub(bounds[0], dst_x);
        if (cut > 0) {
            self->src_right = wrap_sub(self->src_right, cut);
            self->dst_left = bounds[0];
        }

        cut = wrap_sub(bounds[1], dst_y);
        if (cut > 0) {
            self->src_top = wrap_add(self->src_top, cut);
            self->dst_top = bounds[1];
        }

        int32_t slack = wrap_add(wrap_sub(src_width, bounds[2]), dst_x);
        if (slack > 0) {
            self->src_left = wrap_add(self->src_left, slack);
            self->dst_right = bounds[2];
        }

        slack = wrap_add(wrap_sub(src_height, bounds[3]), dst_y);
        if (slack > 0) {
            self->src_bottom = wrap_sub(self->src_bottom, slack);
            self->dst_bottom = bounds[3];
        }

        if (self->src_left >= self->src_right)
            return 1;
        if (self->src_top >= self->src_bottom)
            return 1;
        return 0;
    }
    else {
        self->unscaled = 0;
        int32_t bottom_arg = wrap_add(dst_size[1], dst_y);
        int32_t right_arg = wrap_add(dst_size[0], dst_x);
        WIN32(SetRect, &self->dst_left, dst_x, dst_y, right_arg, bottom_arg);

        int32_t rect_left = self->dst_left;
        int32_t rect_right = self->dst_right;
        int32_t rect_top = self->dst_top;
        int32_t src_left = self->src_left;
        int32_t neg_dst_width = wrap_sub(rect_left, rect_right);
        int32_t rect_bottom = self->dst_bottom;
        int32_t src_top = self->src_top;
        int32_t neg_dst_height = wrap_sub(rect_top, rect_bottom);
        int32_t src_right = self->src_right;
        int32_t src_width = wrap_sub(src_right, src_left);
        int32_t src_bottom = self->src_bottom;
        int32_t src_height = wrap_sub(src_bottom, src_top);

        self->y_error = neg_dst_height;
        int32_t double_x = wrap_add(neg_dst_width, neg_dst_width);
        int32_t double_y = wrap_add(neg_dst_height, neg_dst_height);
        self->x_error = neg_dst_width;
        int32_t neg_wrap_x = wrap_neg(double_x);
        int32_t double_width = wrap_shl1(src_width);
        int32_t double_height = wrap_shl1(src_height);
        int32_t neg_wrap_y = wrap_neg(double_y);
        self->x_add = double_width;
        self->y_add = double_height;
        self->x_wrap = neg_wrap_x;
        self->y_wrap = neg_wrap_y;
        if (neg_wrap_x == 0)
            return 1;
        if (neg_wrap_y == 0)
            return 1;

        int32_t cut_x = wrap_sub(bounds[0], rect_left);
        if (cut_x > 0) {
            int32_t error = wrap_add(wrap_mul(double_width, cut_x), neg_dst_width);
            self->x_error = error;
            if (error > 0) {
                int32_t steps = wrap_add(error / neg_wrap_x, 1);
                int32_t adjust = wrap_mul(neg_wrap_x, steps);
                int32_t new_right = wrap_sub(src_right, steps);
                int32_t new_error = wrap_sub(self->x_error, adjust);
                self->src_right = new_right;
                self->x_error = new_error;
            }
            self->dst_left = bounds[0];
        }

        int32_t cut_y = wrap_sub(bounds[1], self->dst_top);
        if (cut_y > 0) {
            int32_t error = wrap_add(wrap_mul(double_height, cut_y), neg_dst_height);
            self->y_error = error;
            if (error > 0) {
                int32_t steps = wrap_add(error / neg_wrap_y, 1);
                int32_t adjust = wrap_mul(neg_wrap_y, steps);
                int32_t new_top = wrap_add(self->src_top, steps);
                int32_t new_error = wrap_sub(self->y_error, adjust);
                self->src_top = new_top;
                self->y_error = new_error;
            }
            self->dst_top = bounds[1];
        }

        int32_t clip_right = bounds[2];
        if (wrap_sub(rect_right, clip_right) > 0) {
            self->dst_right = clip_right;
        }

        int32_t clip_bottom = bounds[3];
        if (wrap_sub(rect_bottom, clip_bottom) > 0) {
            self->dst_bottom = clip_bottom;
        }

        if (src_left >= self->src_right)
            return 1;
        if (self->src_top >= self->src_bottom)
            return 1;
        if (self->dst_left >= self->dst_right)
            return 1;
        if (self->dst_top >= self->dst_bottom)
            return 1;

        int32_t numerator_x = self->x_add;
        int32_t wrap_x = self->x_wrap;
        int32_t step_x = numerator_x / wrap_x;
        self->x_step = step_x;
        int32_t rem_x = wrap_sub(numerator_x, wrap_mul(step_x, wrap_x));

        int32_t wrap_y = self->y_wrap;
        self->x_add = rem_x;

        int32_t numerator_y = self->y_add;
        int32_t step_y = numerator_y / wrap_y;
        self->y_step = step_y;
        int32_t rem_y = wrap_sub(numerator_y, wrap_mul(step_y, wrap_y));

        int32_t error_y = self->y_error;
        self->y_add = rem_y;

        int32_t error_x = wrap_sub(self->x_error, 1);
        error_y = wrap_sub(error_y, 1);
        self->x_error = error_x;
        self->y_error = error_y;
        return 0;
    }
}
