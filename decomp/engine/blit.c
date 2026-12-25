/* Copying one surface to another */
#include "../types/canvas.h"
#include "../types/surface.h"

GAME_EMPTY_INIT(0x4ad990, Blit_StaticInit)

/* Surface-to-surface blit with pixel-format conversion; dispatches on the two surfaces' pixel formats */
/* what Blit_ClipSetup works out for one blit */
typedef struct BlitClip {
    uint8_t unscaled;
    int32_t src_left, src_top, src_right, src_bottom;
    int32_t dst_left, dst_top, dst_right, dst_bottom;
    int32_t clip[4];
    int32_t x_error, x_add, x_wrap, x_step;
    int32_t y_error, y_add, y_wrap, y_step;
} BlitClip;

/* how a pair of pixel formats gets blitted */
enum {
    BLIT_NONE = 0,        /* pair not handled */
    BLIT_COPY16 = 1,      /* both sides 16 bit, copy as is */
    BLIT_PER_PIXEL = 2,   /* convert pixel by pixel */
    BLIT_SPECIAL = 3,     /* one of the dedicated blit routines */
    BLIT_IGNORE = 5,      /* pair not handled, but only unlock and finish */
};

static void Blit_Copy16(Surface *dst, Surface *src, BlitClip *clip) {
    int32_t dst_pitch = dst->pitch;
    int32_t src_pitch = src->pitch;
    int32_t height = clip->dst_bottom - clip->dst_top;
    int32_t width = clip->dst_right - clip->dst_left;
    int32_t src_gap = src_pitch + (clip->src_left - clip->src_right) * 2;
    int32_t dst_gap = dst_pitch - width * 2;
    uint8_t *from = src->pixels + src_pitch * clip->src_top + clip->src_left * 2;
    uint8_t *to = dst->pixels + dst_pitch * clip->dst_top + clip->dst_left * 2;

    if (clip->unscaled != 0) {
        /* one pixel to get the target aligned, then eight, two and one at a time */
        uint8_t odd = (uint8_t)clip->dst_left & 1;
        int32_t aligned = width;
        if (odd)
            aligned = width - 1;
        int32_t rest = aligned & 7;
        uint8_t last = (uint8_t)rest & 1;
        int32_t pairs = rest >> 1;
        int32_t blocks = aligned >> 3;
        if (height > 0) {
            int32_t rows = height;
            do {
                if (odd) {
                    *(uint16_t *)to = *(uint16_t *)from;
                    to += 2;
                    from += 2;
                }
                if (blocks > 0) {
                    int32_t k = blocks;
                    do {
                        ((uint32_t *)to)[0] = ((uint32_t *)from)[0];
                        ((uint32_t *)to)[1] = ((uint32_t *)from)[1];
                        ((uint32_t *)to)[2] = ((uint32_t *)from)[2];
                        ((uint32_t *)to)[3] = ((uint32_t *)from)[3];
                        from += 16;
                        to += 16;
                    } while (--k);
                }
                if (pairs > 0) {
                    int32_t k = pairs;
                    do {
                        *(uint32_t *)to = *(uint32_t *)from;
                        from += 4;
                        to += 4;
                    } while (--k);
                }
                if (last) {
                    *(uint16_t *)to = *(uint16_t *)from;
                    to += 2;
                    from += 2;
                }
                from += src_gap;
                to += dst_gap;
            } while (--rows);
        }
    } else {
        if (height > 0) {
            uint32_t y_error = clip->y_error;
            int32_t rows = height;
            do {
                y_error += clip->y_add;
                if ((int32_t)y_error >= 0) {
                    from += src_pitch;
                    y_error -= clip->y_wrap;
                }
                uint8_t *row_from = from;
                if (width > 0) {
                    uint8_t *row_to = to;
                    uint32_t x_error = clip->x_error;
                    int32_t cols = width;
                    do {
                        x_error += clip->x_add;
                        if ((int32_t)x_error >= 0) {
                            from += 2;
                            x_error -= clip->x_wrap;
                        }
                        *(uint16_t *)row_to = *(uint16_t *)from;
                        from += clip->x_step * 2;
                        row_to += 2;
                    } while (--cols);
                }
                from = row_from + src_pitch * clip->y_step;
                to += dst_pitch;
            } while (--rows);
        }
    }
}

/* blit through a per-pixel conversion routine; dst_size is the destination pixel size in bytes */
static void Blit_PerPixel(uint32_t convert, int32_t dst_size, Surface *dst, Surface *src, BlitClip *clip) {
    int32_t src_pitch = src->pitch;
    int32_t dst_pitch = dst->pitch;
    int32_t width = clip->dst_right - clip->dst_left;
    int32_t height = clip->dst_bottom - clip->dst_top;
    uint8_t *from = src->pixels + src_pitch * clip->src_top + clip->src_left * 2;
    uint8_t *to = dst->pixels + dst_pitch * clip->dst_top + clip->dst_left * dst_size;

    if (clip->unscaled != 0) {
        int32_t rest = width & 7;
        int32_t blocks = width >> 3;
        int32_t src_gap = src_pitch + (rest + clip->src_left - clip->src_right) * 2;
        int32_t dst_gap = dst_pitch + (rest - width) * dst_size;
        if (height > 0) {
            int32_t rows = height;
            do {
                if (blocks > 0) {
                    int32_t k = blocks;
                    do {
                        for (int32_t i = 0; i < 8; i++)
                            CALL_THIS(convert, to + i * dst_size, from + i * 2);
                        to += 8 * dst_size;
                        from += 16;
                    } while (--k);
                }
                if (rest > 0) {
                    for (int32_t i = 0; i < rest; i++)
                        CALL_THIS(convert, to + i * dst_size, from + i * 2);
                }
                to += dst_gap;
                from += src_gap;
            } while (--rows);
        }
    } else {
        if (height > 0) {
            uint32_t y_error = clip->y_error;
            int32_t rows = height;
            do {
                y_error += clip->y_add;
                if ((int32_t)y_error >= 0) {
                    from += src_pitch;
                    y_error -= clip->y_wrap;
                }
                uint8_t *row_from = from;
                uint8_t *pixel_from = from;
                uint8_t *pixel_to = to;
                uint32_t x_error = clip->x_error;
                if (width > 0) {
                    int32_t cols = width;
                    do {
                        x_error += clip->x_add;
                        if ((int32_t)x_error >= 0) {
                            pixel_from += 2;
                            x_error -= clip->x_wrap;
                        }
                        CALL_THIS(convert, pixel_to, pixel_from);
                        pixel_from += clip->x_step * 2;
                        pixel_to += dst_size;
                    } while (--cols);
                }
                from = row_from + src_pitch * clip->y_step;
                to += dst_pitch;
            } while (--rows);
        }
    }
}

GAME_FN(0x4ad9c0, THISCALL, uint32_t, Surface_BlitConvert, (Surface *self, Surface *src, int32_t x, int32_t y, uint32_t srcRect, uint32_t sizePtr, uint32_t clipRect)) {
    uint32_t kind = BLIT_NONE, fn = 0, fn_arg1 = 0, fn_arg3 = 0;
    int32_t dst_size = 0;
    BlitClip clip;
    uint32_t src_format, dst_format;

    if (CALL(Surface_Lock, self) != 0)
        return 1;
    if (src == 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }
    if (CALL(Surface_Lock, src) != 0) {
        CALL(Surface_Unlock, self);
        return 1;
    }

    src_format = src->format;
    dst_format = self->format;

#define PIXEL_FN(f, d) do { kind = BLIT_PER_PIXEL; fn = (f); dst_size = (d); } while (0)
/* where fn_arg1/fn_arg3 is 0 the original passes an empty by-value tag full of stack junk */
#define SPECIAL_FN(f, t1, t3) do { kind = BLIT_SPECIAL; fn = (f); \
    fn_arg1 = (t1) ? (uint32_t)self : 0; \
    fn_arg3 = (t3) ? (uint32_t)self : 0; } while (0)

    switch (src_format) {
    case PIXELS_565:
        switch (dst_format) {
        case PIXELS_565: kind = BLIT_COPY16; break;
        case PIXELS_555: PIXEL_FN(AT_Pixel555_From565, 2); break;
        case PIXELS_RGB24: PIXEL_FN(AT_Pixel24_Bgr565, 3); break;
        case PIXELS_BGR24: PIXEL_FN(AT_Pixel24_From565, 3); break;
        case PIXELS_RGB32: PIXEL_FN(AT_Pixel32_Bgr565, 4); break;
        case PIXELS_BGR32: PIXEL_FN(AT_Pixel32_From565, 4); break;
        case PIXELS_ALPHA565: PIXEL_FN(AT_Pixel16A_SetOpaque, 4); break;
        }
        break;
    case PIXELS_555:
        switch (dst_format) {
        case PIXELS_PALETTE: PIXEL_FN(AT_Pixel8_From555, 1); break;
        case PIXELS_565: PIXEL_FN(AT_Pixel565_From555, 2); break;
        case PIXELS_555: kind = BLIT_COPY16; break;
        case PIXELS_RGB24: PIXEL_FN(AT_Pixel24_Bgr555, 3); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b4170, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b4580, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b49b0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4b4de0, 1, 1); break;
        }
        break;
    case PIXELS_RGB24:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b50c0, 0, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b5500, 0, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b5930, 0, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b5c70, 0, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b5fe0, 0, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b63c0, 0, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b6790, 0, 1); break;
        }
        break;
    case PIXELS_BGR24:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b6b70, 0, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b6fb0, 0, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b73e0, 0, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b7750, 0, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4b7a90, 0, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4b7e70, 0, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b8240, 0, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4b8620, 0, 1); break;
        }
        break;
    case PIXELS_RGB32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bfd00, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4c0130, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b89f0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b8d40, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c0940, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4b9090, 1, 1); break;
        }
        break;
    case PIXELS_BGR32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b9470, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b98a0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b9cd0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4c11b0, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c1500, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4ba2c0, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ba6a0, 1, 1); break;
        }
        break;
    case PIXELS_ALPHA565:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4baa70, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4baed0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4bb330, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4bb740, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4bbb50, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4bbf70, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4bf0d0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4bc390, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4bc870, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4bcd00, 1, 1); break;
        }
        break;
    case PIXELS_ALPHA555:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bd1a0, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4bd600, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4bda60, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4bde70, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4be280, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4be6b0, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4beae0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4bf0d0, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4bf3d0, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4bf860, 1, 1); break;
        }
        break;
    case PIXELS_RGBA32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4bfd00, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4c0130, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b89f0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4b8d40, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c0560, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c0940, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4c0d10, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4ad0e0, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ad580, 1, 1); break;
        }
        break;
    case PIXELS_BGRA32:
        switch (dst_format) {
        case PIXELS_565: SPECIAL_FN(AT_Blit_0x4b9470, 1, 1); break;
        case PIXELS_555: SPECIAL_FN(AT_Blit_0x4b98a0, 1, 1); break;
        case PIXELS_RGB24: SPECIAL_FN(AT_Blit_0x4b9cd0, 1, 0); break;
        case PIXELS_BGR24: SPECIAL_FN(AT_Blit_0x4c11b0, 1, 0); break;
        case PIXELS_RGB32: SPECIAL_FN(AT_Blit_0x4c1500, 1, 1); break;
        case PIXELS_BGR32: SPECIAL_FN(AT_Blit_0x4c18e0, 1, 1); break;
        case PIXELS_ALPHA565: SPECIAL_FN(AT_Blit_0x4c1cb0, 1, 1); break;
        case PIXELS_ALPHA555: SPECIAL_FN(AT_Blit_0x4c2160, 1, 1); break;
        case PIXELS_RGBA32: SPECIAL_FN(AT_Blit_0x4c2610, 1, 1); break;
        case PIXELS_BGRA32: SPECIAL_FN(AT_Blit_0x4ba020, 1, 1); break;
        }
        break;
    default:
        kind = BLIT_IGNORE;
        break;
    }

#undef PIXEL_FN
#undef SPECIAL_FN

    if (kind == BLIT_NONE) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
        return 2;
    }

    if (kind == BLIT_IGNORE) {
        CALL(Surface_Unlock, src);
        CALL(Surface_Unlock, self);
    } else if (kind == BLIT_SPECIAL) {
        CALL_CDECL(fn, fn_arg1, &src->ready, fn_arg3, &self->ready, self, x, y, srcRect, sizePtr, clipRect);
    } else {
        if (CALL(Blit_ClipSetup, &self->ready, &src->ready, x, y, &clip, srcRect, sizePtr, clipRect) == 0) {
            if (kind == BLIT_COPY16)
                Blit_Copy16(self, src, &clip);
            else
                Blit_PerPixel(fn, dst_size, self, src, &clip);
        }
    }

    CALL(Surface_Unlock, src);
    CALL(Surface_Unlock, self);
    return 0;
}

static void Convert8(uint32_t convert, uint32_t dst, uint32_t src) {
    CALL_THIS(convert, dst, src);
    CALL_THIS(convert, dst + 2, src + 4);
    CALL_THIS(convert, dst + 4, src + 8);
    CALL_THIS(convert, dst + 6, src + 12);
    CALL_THIS(convert, dst + 8, src + 16);
    CALL_THIS(convert, dst + 10, src + 20);
    CALL_THIS(convert, dst + 12, src + 24);
    CALL_THIS(convert, dst + 14, src + 28);
}

/* blits the source picture to this surface's 16-bit pixels, converting one pixel at a time through convert */
static void Blit_24To16(uint32_t convert, Surface *self, CanvasRef *source, int32_t x, int32_t y, int32_t *from,
                        int32_t *size, int32_t *clip_rect) {
    Canvas *canvas = source->canvas;
    BlitClip clip;
    if (CALL(Blit_ClipSetup, &self->ready, &canvas->ready, x, y, &clip, from, size, clip_rect) != 0)
        return;

    int32_t width = clip.dst_right - clip.dst_left;
    int32_t height = clip.dst_bottom - clip.dst_top;
    uint32_t src_pitch = canvas->locked_pitch;
    uint32_t dst_pitch = self->pitch;
    uint32_t src = clip.src_top * src_pitch + clip.src_left * 4 + (uint32_t)canvas->locked_pixels;
    uint32_t dst = clip.dst_top * dst_pitch + (uint32_t)self->pixels + clip.dst_left * 2;

    if (clip.unscaled) {
        int32_t blocks = width >> 3;
        int32_t rest = width & 7;
        uint32_t src_skip = src_pitch + (clip.src_left - clip.src_right + (uint32_t)rest) * 4;
        uint32_t dst_skip = dst_pitch + ((uint32_t)rest - (uint32_t)width) * 2;
        if (height <= 0)
            return;
        int32_t rows = height;
        do {
            if (blocks > 0) {
                int32_t n = blocks;
                do {
                    Convert8(convert, dst, src);
                    dst += 16;
                    src += 32;
                } while (--n != 0);
            }
            if (rest > 0) {
                uint32_t d = dst, s = src;
                int32_t n = rest;
                do {
                    CALL_THIS(convert, d, s);
                    s += 4;
                    d += 2;
                } while (--n != 0);
            }
            dst += dst_skip;
            src += src_skip;
        } while (--rows != 0);
    } else {
        int32_t y_error = clip.y_error;
        uint32_t src_step = clip.x_step * 4;
        uint32_t row_step = src_pitch * clip.y_step;
        if (height <= 0)
            return;
        int32_t rows = height;
        do {
            y_error += clip.y_add;
            if (y_error >= 0) {
                src += src_pitch;
                y_error -= clip.y_wrap;
            }
            uint32_t row_start = src;
            if (width > 0) {
                int32_t x_error = clip.x_error;
                uint32_t d = dst;
                int32_t n = width;
                do {
                    x_error += clip.x_add;
                    if (x_error >= 0) {
                        src += 4;
                        x_error -= clip.x_wrap;
                    }
                    CALL_THIS(convert, d, src);
                    src += src_step;
                    d += 2;
                } while (--n != 0);
            }
            dst += dst_pitch;
            src = row_start + row_step;
        } while (--rows != 0);
    }
}

/* a whole-format blitter; how is whatever it takes in front of the target */
#define BLIT(blitter, how) CALL(blitter, 0, &source->canvas->ready, how, &self->ready, 0, x, y, from, size, clip_rect)

GAME_FN(0x4b3170, THISCALL, uint32_t, Blit_DispatchByMode, (Surface *self, CanvasRef *source, int32_t x, int32_t y,
        int32_t *from, int32_t *size, int32_t *clip_rect)) {
    if (!source->canvas->ready)
        return 1;
    if (CALL(Surface_Lock, self) != 0)
        return 1;

    switch (self->format) {
    case PIXELS_565:
        Blit_24To16(AT_Pixel565_From24, self, source, x, y, from, size, clip_rect);
        break;
    case PIXELS_555:
        Blit_24To16(AT_Pixel555_From24, self, source, x, y, from, size, clip_rect);
        break;
    case PIXELS_RGB24:
        BLIT(Blit_0x4b89f0, ((uint32_t)&self->ready & 0xff000000) | ((uint32_t)self & 0xffffff));
        break;
    case PIXELS_BGR24:
        BLIT(Blit_0x4b8d40, ((uint32_t)&self->ready & 0xff000000) | ((uint32_t)self & 0xffffff));
        break;
    case PIXELS_RGB32:
        BLIT(Blit_0x4ba020, 0);
        break;
    case PIXELS_BGR32:
        BLIT(Blit_0x4c0940, 0);
        break;
    case PIXELS_ALPHA565:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4c0d10, 0);
        else
            BLIT(Blit_0x4c6870, 0);
        break;
    case PIXELS_ALPHA555:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ad0e0, 0);
        else
            BLIT(Blit_0x4c6cb0, 0);
        break;
    case PIXELS_RGBA32:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ba020, 0);
        else
            BLIT(Blit_0x4b9090, 0);
        break;
    case PIXELS_BGRA32:
        if ((uint8_t)VCALL(source, SURFACE_HAS_ALPHA))
            BLIT(Blit_0x4ad580, 0);
        else
            BLIT(Blit_0x4c70f0, 0);
        break;
    }

    CALL(Surface_Unlock, self);
    return 0;
}

/* the one way of mixing two surfaces that isn't there */
GAME_FN(0x4cdb70, THISCALL, uint32_t, Surface_MixNothing,
    (uint8_t *self, uint32_t src, int x, int y, uint32_t level, void *part, void *size, void *clip)) {
    return 0;
}
