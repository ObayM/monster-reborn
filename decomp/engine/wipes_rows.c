/* Wipes: swaying rows, column and row sweeps */
#include "../pictures.h"
#include "../types/surface.h"

/* one of four ways of drawing src onto dst, all or the part in rect */
static void DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t *rect,
                     uint32_t extra, uint32_t last) {
    switch (mode) {
    case 0:
        VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
        break;
    case 1:
        VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
        break;
    case 2:
        VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
        break;
    case 3:
        VCALL(dst, 0x4c, src, x, y, rect, 0, last);
        break;
    }
}

/* Draws the picture in 8x8 cells, the ones whose place in Wipe_DitherOrder the level has reached */
GAME_FN(0x556720, CDECLCALL, uint32_t, Wipe_Dither8,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t level, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (level <= 0)
        return 0;
    if (level >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, offset_x, offset_y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, offset_x, offset_y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, offset_x, offset_y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, src, offset_x, offset_y, 0, 0, last);
        }
    }

    /* from here the width is kept in src's own slot */
    uint32_t source = src;
    int32_t height;
    int32_t rect[4];
    VCALL(source, SURFACE_GET_SIZE, &src, &height);

    for (int32_t y = 0; y < height; y += 8) {
        for (int32_t x = 0; x < (int32_t)src; x += 8) {
            int32_t width = src;
            if (Wipe_DitherOrder[((x >> 3 & 3) + (y >> 1 & ~3)) & 0x0f] <= level >> 4) {
                int32_t left = x < 0 ? 0 : x;
                int32_t top = y < 0 ? 0 : y;
                int32_t right = left + 8 <= width ? left + 8 : width;
                int32_t bottom = top + 8 <= height ? top + 8 : height;
                WIN32(SetRect, rect, left, top, right, bottom);
                DrawPart(mode, dst, source, left + offset_x, top + offset_y, rect, extra, last);
            }
        }
    }
    return 0;
}

/* does nothing */
GAME_FN(0x556f10, CDECLCALL, void, Cosines_Destruct1, (void)) {}

static int32_t Sar16(uint32_t value) {
    if (value & 0x80000000u)
        return (int32_t)(value >> 16) - 0x10000;
    return (int32_t)(value >> 16);
}

/* Renders rows of strips, applying a table-scaled horizontal offset to each row. */
GAME_FN(0x556f20, CDECLCALL, uint32_t, Wipe_SwayRows1,
        (void *object, void *surface, uint32_t x, uint32_t y,
         int32_t amount, uint32_t mode, uint32_t extra, uint32_t flags))
{
    uint8_t *frame = (uint8_t *)guest_frame();

    if (amount <= 0)
        return 0;

    /* a full strength wipe with a known mode is a single plain draw */
    if (amount >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(object, 0x0c, surface, x, y, 0, 0, flags);
        case 1:
            return VCALL(object, 0x08, surface, x, y, 0, 0, flags);
        case 2:
            return VCALL(object, 0x20, surface, x, y, extra, 0, 0, flags);
        case 3:
            return VCALL(object, 0x4c, surface, x, y, 0, 0, flags);
        }
    }

    VCALL(surface, 0x38, frame + 8, frame + 4);

    uint8_t ready = Wipe_Cosines1Ready;
    if ((ready & 1) == 0) {
        Wipe_Cosines1Ready = ready | 1;
        CALL(Cosines_Init, ADDR(Wipe_Cosines1State));
        CALL(Exit_Register, AT_Cosines_Destruct2);
    }

    int32_t height = FIELD(int32_t, frame, 4);
    FIELD(uint32_t, frame, 0x30) = 0;
    if (height <= 0)
        return 0;

    uint32_t row_y = y;
    FIELD(uint32_t, frame, 0x2c) = 1u - y;
    uint32_t table_base = 0xffffff00u - y;

    for (;;) {
        uint32_t top = FIELD(uint32_t, frame, 0x30);
        uint32_t bottom = FIELD(uint32_t, frame, 0x2c) + row_y;
        int32_t right = FIELD(int32_t, frame, 8);

        WIN32(SetRect, frame + 0xc, 0, top, (uint32_t)right, bottom);

        if (mode <= 3) {
            uint32_t index = (table_base + row_y) & 0x1ff;
            uint32_t sway = (uint32_t)Math_Cosines[index] * (0xffu - (uint32_t)amount);
            uint32_t draw_x = x + (uint32_t)Sar16(sway << 1);

            switch (mode) {
            case 0:
                VCALL(object, 0x0c, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            case 1:
                VCALL(object, 0x08, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            case 2:
                VCALL(object, 0x20, surface, draw_x, row_y, extra, frame + 0xc, 0, flags);
                break;
            case 3:
                VCALL(object, 0x4c, surface, draw_x, row_y, frame + 0xc, 0, flags);
                break;
            }
        }

        uint32_t row = FIELD(uint32_t, frame, 0x30) + 1;
        FIELD(uint32_t, frame, 0x30) = row;
        row_y++;
        if ((int32_t)row >= height)
            break;
    }

    return 0;
}

/* does nothing */
GAME_FN(0x5571e0, CDECLCALL, void, Cosines_Destruct2, (void)) {}

/* the scratch frame Wipe_SwayRows2 fills in on its own stack: the surface's size and the clip rect */
struct SwayFrame {
    int32_t rows;        /* 0x00 how many scanlines to draw */
    uint32_t row_bias;   /* 0x04 1 - y_offset, so bias + (row + y_offset) lands on the bottom edge */
    uint32_t width;      /* 0x08 */
    uint8_t rect[0x10];  /* 0x0c the RECT SetRect fills in for each scanline */
};

/* arithmetic right shift by 16 of a 32-bit value, as the original wrote it out */
static int32_t SwayRows2_Sar16(uint32_t value) {
    if (value & 0x80000000u)
        return (int32_t)((value >> 16) | 0xffff0000u);
    return (int32_t)(value >> 16);
}

/* the sway ramp for this row (entries sit 0x20 bytes apart), faded by the remaining shade and added to the base */
static uint32_t ShadedArg(uint32_t row, uint32_t shade, uint32_t base) {
    int32_t ramp = FIELD(int32_t, (void *)(uintptr_t)ADDR(Math_Cosines), (uint32_t)((row & 0x3fu) << 5));
    uint32_t product = (uint32_t)ramp * (0xffu - shade);
    return (uint32_t)SwayRows2_Sar16(product) + base;
}

/* draws one-pixel-high shaded scanlines from a source surface into a destination surface */
GAME_FN(0x5571f0, CDECLCALL, uint32_t, Wipe_SwayRows2,
        (void *dst, void *src, uint32_t base, uint32_t y_offset,
         uint32_t shade, uint32_t mode, void *clip, uint32_t flags))
{
    if ((int32_t)shade <= 0)
        return 0;

    /* no shading left: plain blits of the whole area */
    if ((int32_t)shade >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0: return VCALL(dst, 0x0c, src, base, y_offset, 0u, 0u, flags);
        case 1: return VCALL(dst, 0x08, src, base, y_offset, 0u, 0u, flags);
        case 2: return VCALL(dst, 0x20, src, base, y_offset, clip, 0u, 0u, flags);
        case 3: return VCALL(dst, 0x4c, src, base, y_offset, 0u, 0u, flags);
        }
        return 0;
    }

    struct SwayFrame *frame = (struct SwayFrame *)guest_frame();
    VCALL(src, 0x38, &frame->width, frame);

    if (!(Wipe_Cosines2Ready & 1)) {
        Wipe_Cosines2Ready |= 1;
        CALL(Cosines_Init, &Wipe_Cosines);
        CALL(Exit_Register, AT_Cosines_Destruct3);
    }

    if (frame->rows > 0) {
        frame->row_bias = 1u - y_offset;

        for (int32_t row = 0; row < frame->rows; row++) {
            uint32_t width = frame->width;
            uint32_t dst_y = (uint32_t)row + y_offset;
            uint32_t bottom = frame->row_bias + dst_y;

            WIN32(SetRect, frame->rect, 0u, (uint32_t)row, width, bottom);

            if (mode <= 3) {
                switch (mode) {
                case 0: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x0c, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                case 1: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x08, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                case 2: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x20, src, shaded, dst_y, clip, frame->rect, 0u, flags);
                    break;
                }
                case 3: {
                    uint32_t shaded = ShadedArg((uint32_t)row, shade, base);
                    VCALL(dst, 0x4c, src, shaded, dst_y, frame->rect, 0u, flags);
                    break;
                }
                }
            }
        }
    }

    return 0;
}

/* does nothing */
GAME_FN(0x557490, CDECLCALL, void, Cosines_Destruct3, (void)) {}

static uint32_t SwayRows3_Sar16(uint32_t x) {
    return (x & 0x80000000u) ? ~((~x) >> 16) : (x >> 16);
}

/* the frame slots this function uses: the surface fills in width and height, each scanline draws through one rectangle */
struct SwayRows3_SwayFrame {
    uint32_t unused;   /* 0x00 */
    uint32_t height;   /* 0x04 */
    uint32_t width;    /* 0x08 */
    uint32_t rect[4];  /* 0x0c */
    uint32_t pad[4];   /* 0x1c */
    uint32_t bottom;   /* 0x2c */
    uint32_t row;      /* 0x30  index of the scanline being drawn */
};

/* draws scanlines of a source region using the selected alpha/blend mode */
GAME_FN(0x5574a0, CDECLCALL, uint32_t, Wipe_SwayRows3,
        (void *dst, void *src, uint32_t x, uint32_t y, int32_t alpha, uint32_t mode,
         uint32_t arg7, uint32_t arg8))
{
    struct SwayRows3_SwayFrame *frame = (struct SwayRows3_SwayFrame *)guest_frame();

    if (alpha <= 0) return 0;

    /* an opaque source with one of the plain modes draws in a single call */
    if (alpha >= 256 && mode <= 3) {
        switch (mode) {
        case 0: return VCALL(dst, 0x0c, src, x, y, 0u, 0u, arg8);
        case 1: return VCALL(dst, 0x08, src, x, y, 0u, 0u, arg8);
        case 2: return VCALL(dst, 0x20, src, x, y, arg7, 0u, 0u, arg8);
        case 3: return VCALL(dst, 0x4c, src, x, y, 0u, 0u, arg8);
        }
    }

    /* the source reports its size */
    VCALL(src, 0x38, &frame->width, &frame->height);

    uint8_t flags = GAME_VAR(uint8_t, 0x00a52ec9);
    if ((flags & 1) == 0) {
        GAME_VAR(uint8_t, 0x00a52ec9) = flags | 1;
        CALL(Cosines_Init, (void *)(uintptr_t)0x00a52ec8);
        CALL(Exit_Register, AT_Cosines_Destruct4);
    }

    frame->row = 0;
    if ((int32_t)frame->height <= 0) return 0;

    uint32_t phase = 0xffffff00u;
    frame->bottom = 1u - y;

    for (;;) {
        WIN32(SetRect, frame->rect, 0u, frame->row, frame->width, frame->bottom + y);

        if (mode <= 3) {
            uint32_t sway = SwayRows3_Sar16(Math_Cosines[phase & 0x1ff] * (255u - alpha));
            switch (mode) {
            case 0: VCALL(dst, 0x0c, src, x + sway, y, frame->rect, 0u, arg8); break;
            case 1: VCALL(dst, 0x08, src, x + sway, y, frame->rect, 0u, arg8); break;
            case 2: VCALL(dst, 0x20, src, x + sway, y, arg7, frame->rect, 0u, arg8); break;
            case 3: VCALL(dst, 0x4c, src, x + sway, y, frame->rect, 0u, arg8); break;
            }
        }

        uint32_t nextRow = frame->row + 1;
        int32_t height = frame->height;
        y += 1;
        phase += 8;
        frame->row = nextRow;
        if ((int32_t)nextRow >= height) break;
    }

    return 0;
}

/* does nothing */
GAME_FN(0x557750, CDECLCALL, void, Cosines_Destruct4, (void)) {}

/* Draws src over dst faded in by progress (0 to 0x100), in one of four ways */
GAME_FN(0x557760, CDECLCALL, uint32_t, Wipe_Fade,
        (uint32_t dst, uint32_t src, uint32_t x, uint32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    if (progress <= 0)
        return 0;

    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        default:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    uint32_t picture = src;
    int32_t level = progress;

    /* the size is written over two of the argument slots */
    uint8_t *frame = (uint8_t *)guest_frame();
    VCALL(src, SURFACE_GET_SIZE, (uint32_t)(frame + 0x20), (uint32_t)(frame + 0x14));

    if (mode > 3)
        return 0xffffffff;

    uint32_t to = ORIG_STACK(uint32_t, 0x10);
    uint32_t to_x = ORIG_STACK(uint32_t, 0x18);
    uint32_t to_y = ORIG_STACK(uint32_t, 0x1c);
    uint32_t flags = ORIG_STACK(uint32_t, 0x2c);
    switch (mode) {
    case 0:
        return VCALL(to, 0x18, picture, to_x, to_y, level, 0, 0, flags);
    case 1:
        return VCALL(to, 0x10, picture, to_x, to_y, level, 0, 0, flags);
    case 2:
        return VCALL(to, 0x20, picture, to_x, to_y, level, 0, 0, flags);
    default:
        return VCALL(to, SURFACE_DRAW_FADED, picture, to_x, to_y, level, 0, 0, flags);
    }
}

/* Forwards eight arguments, plus constants 1 and 0x10, to Wipe_ColumnStripsRun. */
GAME_FN(0x557ce0, CDECLCALL, uint32_t, Wipe_ColumnsFromLeft16,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_ColumnStripsRun, arg2, arg1, arg3, arg4, arg5, 1, arg6, arg7, 0x10, arg8);
}

/* Forwards eight arguments, plus constants 0 and 0x10, to Wipe_ColumnStripsRun. */
GAME_FN(0x557d20, CDECLCALL, uint32_t, Wipe_ColumnsFromRight16,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_ColumnStripsRun, arg2, arg1, arg3, arg4, arg5, 0, arg6, arg7, 0x10, arg8);
}

/* Forwards eight arguments, plus constants 1 and 8, to Wipe_ColumnStripsRun. */
GAME_FN(0x557d60, CDECLCALL, uint32_t, Wipe_ColumnsFromLeft8,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_ColumnStripsRun, arg2, arg1, arg3, arg4, arg5, 1, arg6, arg7, 8, arg8);
}

/* Forwards eight arguments, reordered, to Wipe_ColumnStripsRun. */
GAME_FN(0x557da0, CDECLCALL, uint32_t, Wipe_ColumnsFromRight8,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_ColumnStripsRun, arg2, arg1, arg3, arg4, arg5, 0, arg6, arg7, 8, arg8);
}

/* Forwards eight arguments, reordered, plus constants 1 and 0x10, to Wipe_RowStripsRun. */
GAME_FN(0x557de0, CDECLCALL, uint32_t, Wipe_RowsFromTop16,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_RowStripsRun, arg2, arg1, arg3, arg4, arg5, 1, arg6, arg7, 0x10, arg8);
}

/* Forwards eight arguments, plus constants 0 and 0x10, to Wipe_RowStripsRun. */
GAME_FN(0x557e20, CDECLCALL, uint32_t, Wipe_RowsFromBottom16,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_RowStripsRun, arg2, arg1, arg3, arg4, arg5, 0, arg6, arg7, 0x10, arg8);
}

/* Forwards eight arguments, reordered, plus constants 1 and 8, to Wipe_RowStripsRun. */
GAME_FN(0x557e60, CDECLCALL, uint32_t, Wipe_RowsFromTop8,
        (uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, uint32_t arg6, uint32_t arg7, uint32_t arg8)) {
    return CALL(Wipe_RowStripsRun, arg2, arg1, arg3, arg4, arg5, 1, arg6, arg7, 8, arg8);
}

/* forwards ten arguments to Wipe_RowStripsRun with two arguments reordered and two constants inserted */
GAME_FN(0x557ea0, CDECLCALL, uint32_t, Wipe_RowsFromBottom8,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4, uint32_t p5,
         uint32_t p6, uint32_t p7, uint32_t p8, uint32_t p9, uint32_t p10))
{
    return CALL(Wipe_RowStripsRun, p2, p1, p3, p4, p5, 0, p6, p7, 8, p8);
}

/* forwards eight arguments in a reordered layout, with a constant 1, to Wipe_SmearColumnsRun */
GAME_FN(0x557ee0, CDECLCALL, uint32_t, Wipe_SmearColumns,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    return CALL(Wipe_SmearColumnsRun, p2, p1, p3, p4, p5, 1, p6, p7, p8);
}

/* forwards eight arguments in a reordered layout, with a constant 0, to Wipe_SmearColumnsRun */
GAME_FN(0x557f20, CDECLCALL, uint32_t, Wipe_SmearColumnsBack,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    return CALL(Wipe_SmearColumnsRun, p2, p1, p3, p4, p5, 0, p6, p7, p8);
}

/* forwards eight arguments in a reordered layout, with a constant 1, to Wipe_SmearRowsRun */
GAME_FN(0x557f60, CDECLCALL, uint32_t, Wipe_SmearRows,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    return CALL(Wipe_SmearRowsRun, p2, p1, p3, p4, p5, 1, p6, p7, p8);
}

/* forwards eight arguments in a reordered layout, with a constant 0, to Wipe_SmearRowsRun */
GAME_FN(0x557fa0, CDECLCALL, uint32_t, Wipe_SmearRowsBack,
        (uint32_t p1, uint32_t p2, uint32_t p3, uint32_t p4,
         uint32_t p5, uint32_t p6, uint32_t p7, uint32_t p8))
{
    return CALL(Wipe_SmearRowsRun, p2, p1, p3, p4, p5, 0, p6, p7, p8);
}

/* the frame from its scratch slots up to the arguments */
typedef struct SmearFrame {
    uint32_t unused_00;
    uint32_t dst_width;
    uint32_t dst_height;
    uint32_t at_x;
    uint32_t height;
    int32_t left;           /* left to bottom are the RECT drawn */
    uint32_t top;
    int32_t right;
    uint32_t bottom;
    uint32_t unused_24;
    uint32_t src;           /* the measuring call writes the width here */
    uint32_t dst;
    uint32_t x;
    uint32_t y;
    uint32_t src_height;
    uint8_t from_right;
    uint8_t unused_3d[3];
    uint32_t mode;
    uint32_t extra;
    uint32_t last;
} SmearFrame;

/* advances the smear-columns wipe by one step, drawing through the two objects' virtual methods */
GAME_FN(0x557fe0, CDECLCALL, uint32_t, Wipe_SmearColumnsRun, (uint32_t src_obj, uint32_t dst_obj, uint32_t x_pos,
                                                   uint32_t y_pos, int32_t step, uint32_t flags,
                                                   uint32_t mode, uint32_t mode_arg, uint32_t color))
{
    if (step <= 0) {
        return 0;
    }

    /* a full step goes out as a single draw on the destination object */
    if (step >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst_obj, SURFACE_DRAW, src_obj, x_pos, y_pos, 0, 0, color);
        case 1:
            return VCALL(dst_obj, SURFACE_COPY_KEYED, src_obj, x_pos, y_pos, 0, 0, color);
        case 2:
            return VCALL(dst_obj, 0x20, src_obj, x_pos, y_pos, mode_arg, 0, 0, color);
        case 3:
            return VCALL(dst_obj, 0x4c, src_obj, x_pos, y_pos, 0, 0, color);
        }
    }

    volatile SmearFrame *frame = (volatile SmearFrame *)guest_frame();

    /* the two query calls write their results back into the frame slots they are passed */
    uint32_t src = frame->src;
    VCALL(src, SURFACE_GET_SIZE, (uint32_t)&frame->src, (uint32_t)&frame->src_height);

    uint32_t dst = frame->dst;
    VCALL(dst, SURFACE_GET_SIZE, (uint32_t)&frame->dst_width, (uint32_t)&frame->dst_height);

    uint32_t height = frame->src_height;
    uint32_t width = frame->src;

    frame->height = height;
    frame->bottom = height;
    frame->top = 0;

    int32_t columns = (int32_t)((uint32_t)width * (uint32_t)step) / 256;

    uint32_t left;
    if (frame->from_right != 0) {
        frame->right = width;
        left = width - (uint32_t)columns;
        frame->left = left;
    } else {
        frame->right = (uint32_t)columns;
        left = 0;
        frame->left = 0;
    }

    uint32_t right_edge = frame->right;
    uint32_t draw_flags = frame->last;
    uint32_t base_x = frame->x;

    /* draw the columns this step reveals */
    if (left != right_edge) {
        uint32_t draw_mode = frame->mode;
        if (draw_mode <= 3) {
            uint32_t to_y = frame->y;
            uint32_t draw_x = left + base_x;
            switch (draw_mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, src, draw_x, to_y, (uint32_t)&frame->left, 0, draw_flags);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, src, draw_x, to_y, (uint32_t)&frame->left, 0, draw_flags);
                break;
            case 2: {
                uint32_t extra = frame->extra;
                VCALL(dst, 0x20, src, draw_x, to_y, extra, (uint32_t)&frame->left, 0, draw_flags);
                break;
            }
            case 3:
                VCALL(dst, 0x4c, src, draw_x, to_y, (uint32_t)&frame->left, 0, draw_flags);
                break;
            }
        }
    }

    /* then draw the smear column ahead of it */
    uint32_t old_left = frame->left;
    uint32_t draw_x;
    uint32_t at_x;
    uint32_t new_left;
    if (frame->from_right != 0) {
        draw_x = 0;
        frame->right = old_left;
        at_x = old_left + base_x;
        new_left = old_left - 1;
        frame->left = new_left;
    } else {
        uint32_t right = frame->right;
        draw_x = right + base_x;
        frame->right = right + 1;
        uint32_t dst_length = frame->dst_width;
        uint32_t value = dst_length - right;
        frame->left = right;
        value -= base_x;
        at_x = value;
        new_left = right;
    }

    frame->at_x = at_x;
    if ((int32_t)new_left < 0) {
        frame->left = 0;
    }

    uint32_t width_now = frame->src;
    uint32_t right_now = frame->right;
    if ((int32_t)right_now > (int32_t)width_now) {
        frame->right = width_now;
    }

    uint32_t last_mode = frame->mode;
    if (last_mode <= 3) {
        uint32_t to_y = frame->y;
        switch (last_mode) {
        case 0:
            VCALL(dst, SURFACE_DRAW, src, draw_x, to_y, (uint32_t)&frame->left, (uint32_t)&frame->at_x, draw_flags);
            break;
        case 1:
            VCALL(dst, SURFACE_COPY_KEYED, src, draw_x, to_y, (uint32_t)&frame->left, (uint32_t)&frame->at_x, draw_flags);
            break;
        case 2: {
            uint32_t extra = frame->extra;
            VCALL(dst, 0x20, src, draw_x, to_y, extra, (uint32_t)&frame->left, (uint32_t)&frame->at_x, draw_flags);
            break;
        }
        case 3:
            VCALL(dst, 0x4c, src, draw_x, to_y, (uint32_t)&frame->left, (uint32_t)&frame->at_x, draw_flags);
            break;
        }
    }

    return 0;
}

static uint32_t VtableFn(uint32_t obj, uint32_t slot) {
    return *(uint32_t *)(*(uint32_t *)obj + slot);
}

/* Draws an image with `count` (of 256) of its rows smeared. The mode picks one of four draw functions */
GAME_FN(0x5582e0, CDECLCALL, uint32_t, Wipe_SmearRowsRun,
        (uint32_t image_arg, uint32_t target_arg, uint32_t x, uint32_t y_arg,
         uint32_t count_arg, uint32_t from_end, uint32_t mode, uint32_t extra, uint32_t color_arg))
{
    int32_t count = (int32_t)count_arg;
    uint32_t initial_mode = mode;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && initial_mode <= 3) {
        switch (initial_mode) {
        case 0:
            return CALL_THIS(VtableFn(target_arg, 0xc), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        case 1:
            return CALL_THIS(VtableFn(target_arg, 0x8), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        case 2:
            return CALL_THIS(VtableFn(target_arg, 0x20), target_arg, image_arg, x, y_arg, extra, 0, 0, color_arg);
        case 3:
            return CALL_THIS(VtableFn(target_arg, 0x4c), target_arg, image_arg, x, y_arg, 0, 0, color_arg);
        }
    }

    uint32_t args[9];
    args[0] = image_arg;
    args[1] = target_arg;
    args[2] = x;
    args[3] = y_arg;
    args[4] = count_arg;
    args[5] = from_end;
    args[6] = mode;
    args[7] = extra;
    args[8] = color_arg;

    uint32_t box[8];
    box[0] = ORIG_STACK(uint32_t, 0x10);
    box[1] = ORIG_STACK(uint32_t, 0x14);

    uint32_t image = args[0];
    CALL_THIS(VtableFn(image, 0x38), image, (uint32_t)&args[4], (uint32_t)&args[0]);

    uint32_t target = args[1];
    CALL_THIS(VtableFn(target, 0x38), target, (uint32_t)&box[1], (uint32_t)&box[0]);

    /* args[4] by args[0] is the image's size, box[1] by box[0] the target's */
    uint32_t width = args[4];
    uint32_t height = args[0];

    box[2] = width;
    box[6] = width;
    box[4] = 0;

    int32_t rows = (int32_t)(height * (uint32_t)count) / 256;

    if ((uint8_t)args[5] != 0) {
        box[7] = height;
        box[5] = height - (uint32_t)rows;
    } else {
        box[7] = (uint32_t)rows;
        box[5] = 0;
    }

    uint32_t color = args[8];
    uint32_t y = args[3];

    if (initial_mode <= 3) {
        switch (args[6]) {
        case 0:
            CALL_THIS(VtableFn(target, 0xc), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        case 1:
            CALL_THIS(VtableFn(target, 0x8), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        case 2:
            CALL_THIS(VtableFn(target, 0x20), target, image, args[2],
                      box[5] + y, args[7], (uint32_t)&box[4], 0, color);
            break;
        case 3:
            CALL_THIS(VtableFn(target, 0x4c), target, image, args[2],
                      box[5] + y, (uint32_t)&box[4], 0, color);
            break;
        }
    }

    int32_t top = (int32_t)box[5];
    if (top < 0) {
        return 0;
    }

    int32_t c_bound = (int32_t)args[0];
    if ((int32_t)box[7] > c_bound) {
        return 0;
    }

    uint32_t smear_y;
    if ((uint8_t)args[5] != 0) {
        smear_y = 0;
        box[7] = (uint32_t)top;
        box[5] = (uint32_t)top - 1;
        box[3] = (uint32_t)top + y;
        if ((int32_t)((uint32_t)top - 1) < 0) {
            box[5] = 0;
        }
    } else {
        uint32_t bottom = box[7];
        smear_y = bottom + y;
        box[7] = bottom + 1;
        box[5] = bottom;
        box[3] = box[0] - bottom - y;
        if ((int32_t)bottom < 0) {
            box[5] = 0;
        }
    }

    uint32_t limit = args[0];
    if ((int32_t)box[7] > (int32_t)limit) {
        box[7] = limit;
    }

    uint32_t last_mode = args[6];
    if (last_mode > 3) {
        return 0;
    }

    switch (last_mode) {
    case 0:
        CALL_THIS(VtableFn(target, 0xc), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 1:
        CALL_THIS(VtableFn(target, 0x8), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 2:
        CALL_THIS(VtableFn(target, 0x20), target, image, args[2], smear_y, args[7],
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    case 3:
        CALL_THIS(VtableFn(target, 0x4c), target, image, args[2], smear_y,
                  (uint32_t)&box[4], (uint32_t)&box[2], color);
        break;
    }

    return 0;
}

/* the original function's stack frame, so the slots stay at their original offsets */
typedef struct WipeFrame {
    uint8_t unused_00[8];
    int32_t shown;          /* 0x08 */
    int32_t remaining;      /* 0x0c */
    int32_t height;         /* 0x10 */
    int32_t columns;        /* 0x14  how many are open by now */
    int32_t strips;         /* 0x18 */
    int32_t rect[4];        /* 0x1c */
    uint8_t unused_2c[4];
    int32_t args[10];       /* 0x30  the arguments; args[0] receives the width, args[4] becomes the offset */
} WipeFrame;
_Static_assert(offsetof(WipeFrame, rect) == 0x1c && offsetof(WipeFrame, args) == 0x30, "WipeFrame");

/* x / 256, truncating toward zero the way a signed division rounds */
static int32_t Div256(uint32_t x) {
    if (x & 0x80000000u)
        x += 0xffu;
    return (int32_t)((x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0));
}

/* Strips of columns open one after another. */
GAME_FN(0x558600, CDECLCALL, uint32_t, Wipe_ColumnStripsRun,
        (uint32_t picture, uint32_t target, int32_t x, int32_t y, int32_t progress, uint32_t to_right,
         uint32_t mode, uint32_t extra, int32_t strip_width, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(target, SURFACE_DRAW, picture, x, y, 0, 0, last);
        case 1:
            return VCALL(target, SURFACE_COPY_KEYED, picture, x, y, 0, 0, last);
        case 2:
            return VCALL(target, 0x20, picture, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(target, 0x4c, picture, x, y, 0, 0, last);
        }
    }

    WipeFrame *frame = (WipeFrame *)guest_frame();
    frame->args[0] = picture;
    frame->args[1] = target;
    frame->args[2] = x;
    frame->args[3] = y;
    frame->args[4] = progress;
    frame->args[5] = to_right;
    frame->args[6] = mode;
    frame->args[7] = extra;
    frame->args[8] = strip_width;
    frame->args[9] = last;
    frame->height = 0;
    VCALL(picture, SURFACE_GET_SIZE, frame->args, &frame->height);
    int32_t width = frame->args[0];
    strip_width = frame->args[8];

    frame->rect[1] = 0;
    frame->shown = 0;
    int32_t strips = (width + strip_width + 1) / strip_width;
    frame->strips = strips;
    int32_t columns = Div256(((uint32_t)strips + (uint32_t)strip_width) * (uint32_t)progress);
    frame->columns = columns;
    frame->rect[3] = frame->height;
    if (strips <= 0)
        return 0;

    target = frame->args[1];
    y = frame->args[3];
    last = frame->args[9];
    frame->args[4] = 0;
    frame->remaining = columns;

    for (;;) {
        if (frame->shown >= columns)
            return 0;

        int32_t chunk = frame->remaining;
        if (chunk > strip_width)
            chunk = strip_width;
        int32_t offset = frame->args[4];
        frame->rect[0] = offset;

        int32_t left;
        int32_t right;
        if (frame->args[5] & 0xff) {
            right = offset + chunk;
            frame->rect[2] = right;
            left = offset;
        } else {
            right = width - offset;
            frame->rect[2] = right;
            left = right - chunk;
            frame->rect[0] = left;
        }
        if (right > width) {
            right = width - 1;
            frame->rect[2] = right;
        }
        if (left < 0) {
            left = 0;
            frame->rect[0] = left;
        }

        mode = frame->args[6];
        if (mode <= 3) {
            int32_t draw_x = left + frame->args[2];
            switch (mode) {
            case 0:
                VCALL(target, SURFACE_DRAW, picture, draw_x, y, frame->rect, 0, last);
                break;
            case 1:
                VCALL(target, SURFACE_COPY_KEYED, picture, draw_x, y, frame->rect, 0, last);
                break;
            case 2:
                VCALL(target, 0x20, picture, draw_x, y, frame->args[7], frame->rect, 0, last);
                break;
            case 3:
                VCALL(target, 0x4c, picture, draw_x, y, frame->rect, 0, last);
                break;
            }
        }

        frame->shown++;
        frame->remaining--;
        frame->args[4] += strip_width;
        if (frame->shown >= strips)
            return 0;
    }
}

/* Strips of rows open one after another. */
GAME_FN(0x558880, CDECLCALL, uint32_t, Wipe_RowStripsRun,
        (uint32_t image, uint32_t target, uint32_t x, uint32_t y, uint32_t amount,
         uint32_t from_top, uint32_t mode, uint32_t extra, uint32_t strip, uint32_t color)) {
    int32_t count = (int32_t)amount;

    if (count <= 0) {
        return 0;
    }

    if (count >= 0x100 && mode <= 3u) {
        uint32_t vtbl = *(volatile uint32_t *)target;

        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_DRAW), target, image, x, y, 0, 0, color);
        case 1:
            return CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_COPY_KEYED), target, image, x, y, 0, 0, color);
        case 2:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x20), target, image, x, y, extra, 0, 0, color);
        default:
            return CALL_THIS(FIELD(uint32_t, vtbl, 0x4c), target, image, x, y, 0, 0, color);
        }
    }

    /* the image parameter is reused for the height and amount for how far down the strips are */
    uint32_t obj = image;
    uint32_t width;
    VCALL(obj, SURFACE_GET_SIZE, &width, &image);

    int32_t strips = (int32_t)(image + strip + 1u) / (int32_t)strip;
    int32_t total = (int32_t)(((uint32_t)strips + strip) * (uint32_t)count) / 256;
    uint32_t clip[4];
    clip[0] = 0;
    clip[2] = width;
    if (strips <= 0) {
        return 0;
    }

    amount = 0;
    int32_t i = 0, left = total;
    do {
        if (i >= total) {
            break;
        }
        uint32_t chunk = left > (int32_t)strip ? strip : (uint32_t)left;
        uint32_t top, bottom;
        if ((uint8_t)from_top != 0) {
            top = amount;
            bottom = amount + chunk;
        } else {
            bottom = image - amount;
            top = bottom - chunk;
        }
        if ((int32_t)bottom > (int32_t)image) {
            bottom = image - 1u;
        }
        if ((int32_t)top < 0) {
            top = 0;
        }
        clip[1] = top;
        clip[3] = bottom;

        uint32_t row_y = top + y;
        switch (mode) {
        case 0:
            VCALL(target, SURFACE_DRAW, obj, x, row_y, clip, 0, color);
            break;
        case 1:
            VCALL(target, SURFACE_COPY_KEYED, obj, x, row_y, clip, 0, color);
            break;
        case 2:
            VCALL(target, 0x20, obj, x, row_y, extra, clip, 0, color);
            break;
        case 3:
            VCALL(target, 0x4c, obj, x, row_y, clip, 0, color);
            break;
        }

        i++;
        left--;
        amount += strip;
    } while (i < strips);

    return 0;
}
