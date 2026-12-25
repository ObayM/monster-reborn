/* Wipes: flips, specks, growing blocks */
#include "../pictures.h"
#include "../types/surface.h"

/* the frame from the rectangle up to the arguments */
typedef struct FlipFrame {
    int32_t rect[4];
    uint32_t unused_10;
    uint32_t dst;
    int32_t src;        /* the measuring call writes the height here */
    uint32_t x;
    uint32_t y;
    int32_t progress;   /* the measuring call writes the width here */
    uint32_t mode;
    uint32_t extra;
    int32_t last;       /* then the next row */
} FlipFrame;

/* Draws src onto dst upside down, one row at a time */
GAME_FN(0x54e030, CDECLCALL, uint32_t, Wipe_FlipRows,
        (uint32_t dst_arg, uint32_t src_arg, uint32_t x_arg, uint32_t y_arg, int32_t progress, uint32_t mode_arg,
         uint32_t extra_arg, uint32_t last)) {
    FlipFrame *frame = (FlipFrame *)guest_frame();

    if (frame->progress <= 0)
        return 0;

    if (frame->progress >= 0x100 && frame->mode <= 3) {
        uint32_t dst = frame->dst;
        uint32_t image = frame->src;
        uint32_t x = frame->x;
        uint32_t y = frame->y;
        uint32_t extra = frame->extra;
        uint32_t flags = frame->last;

        switch (frame->mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, image, x, y, 0, 0, flags);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, image, x, y, 0, 0, flags);
        case 2:
            return VCALL(dst, 0x20, image, x, y, extra, 0, 0, flags);
        default:
            return VCALL(dst, 0x4c, image, x, y, 0, 0, flags);
        }
    }

    uint32_t image = frame->src;
    VCALL(image, SURFACE_GET_SIZE, &frame->progress, &frame->src);

    int32_t height = frame->src;
    if (height <= 0)
        return 0;

    uint32_t dst = frame->dst;
    uint32_t flags = frame->last;
    int32_t y = 0;
    do {
        int32_t next = y + 1;
        frame->last = next;
        WIN32(SetRect, frame->rect, 0, y, frame->progress, next);

        uint32_t mode = frame->mode;
        uint32_t x = frame->x;
        uint32_t to_y = frame->y;
        uint32_t extra = frame->extra;
        uint32_t row = (uint32_t)frame->src - (uint32_t)y + to_y - 1;

        switch (mode) {
        case 0:
            VCALL(dst, SURFACE_DRAW, image, x, row, frame->rect, 0, flags);
            break;
        case 1:
            VCALL(dst, SURFACE_COPY_KEYED, image, x, row, frame->rect, 0, flags);
            break;
        case 2:
            VCALL(dst, 0x20, image, x, row, extra, frame->rect, 0, flags);
            break;
        case 3:
            VCALL(dst, 0x4c, image, x, row, frame->rect, 0, flags);
            break;
        }

        y = frame->last;
        height = frame->src;
    } while (y < height);

    return 0;
}

/* does nothing */
GAME_FN(0x54e550, CDECLCALL, void, Wipe_DoNothing, (void)) {}

/* does nothing */
GAME_FN(0x54e880, CDECLCALL, void, Wipe_DoNothingToo, (void)) {}

/* the frame from its scratch slots up to the arguments */
typedef struct JitterFrame {
    int32_t unused_00;
    int32_t height;
    int32_t spread;
    int32_t half;
    int32_t width;
    int32_t rect[4];
    int32_t unused_24;
    uint32_t dst;
    uint32_t src;
    int32_t offset_x;
    int32_t offset_y;   /* then 1 - offset_y */
    int32_t progress;   /* then the row */
    uint32_t mode;
    uint32_t extra;
    uint32_t last;
} JitterFrame;

/* Draws src row by row, each pushed sideways by a random amount that shrinks as progress grows */
GAME_FN(0x54e890, CDECLCALL, uint32_t, Wipe_JitterRows,
        (uint32_t dst_arg, uint32_t src_arg, int32_t x_arg, int32_t y_arg, int32_t progress_arg, int32_t mode_arg,
         uint32_t extra_arg, uint32_t last_arg)) {
    JitterFrame *frame = (JitterFrame *)guest_frame();

    int32_t progress = frame->progress;
    if (progress <= 0)
        return 0;

    uint32_t mode_now = frame->mode;
    if (progress >= 0x100 && mode_now <= 3) {
        uint32_t dst = frame->dst;
        uint32_t src = frame->src;
        int32_t x = frame->offset_x;
        int32_t y = frame->offset_y;
        uint32_t extra = frame->extra;
        uint32_t last = frame->last;
        switch (mode_now) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, src, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, src, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, src, x, y, 0, 0, last);
        }
    }

    uint32_t picture = frame->src;
    VCALL(picture, SURFACE_GET_SIZE, &frame->width, &frame->height);

    int32_t height = frame->height;
    frame->progress = 0;
    if (height <= 0)
        return 0;

    uint32_t dst = frame->dst;
    int32_t y = frame->offset_y;
    int32_t spread = 0x100 - progress;
    frame->spread = spread;
    frame->half = spread >> 1;
    frame->offset_y = 1 - y;

    for (;;) {
        int32_t divisor = frame->spread;
        int32_t rest = (int32_t)CALL(Rand_Next) % divisor;
        int32_t jitter = rest - frame->half;

        int32_t bottom = frame->offset_y + y;
        WIN32(SetRect, frame->rect, 0, frame->progress, frame->width, bottom);

        uint32_t mode = frame->mode;
        if (mode <= 3) {
            int32_t x = jitter + frame->offset_x;
            uint32_t last = frame->last;
            uint32_t extra = frame->extra;
            uint32_t src = frame->src;
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, src, x, y, frame->rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, src, x, y, frame->rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, src, x, y, extra, frame->rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, src, x, y, frame->rect, 0, last);
                break;
            }
        }

        int32_t next = frame->progress + 1;
        y++;
        frame->progress = next;
        if (!(next < frame->height))
            break;
    }
    return 0;
}

/* Draws random 4x2 specks of src over dst, more of them towards the top and the later */
GAME_FN(0x54f170, CDECLCALL, uint32_t, Wipe_SpecksFromTop,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;

    if (progress >= 0x100 && mode <= 3) {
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

    uint32_t picture = src;
    int32_t measured;
    /* the height comes back in src's slot */
    VCALL(picture, SURFACE_GET_SIZE, &measured, &src);

    int32_t width = measured;
    int32_t height = src;

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            int32_t roll = CALL(Rand_Next) & 0xff;
            /* the further down a speck sits, the likelier it is skipped */
            if (roll > ((height - y - 1) << 8) / height + progress * 2 - 0x100)
                continue;

            int32_t speck_width = 4;
            int32_t speck_height = 2;
            if (x + 4 > width)
                speck_width = width - x;
            if (y + 2 > height)
                speck_height = height - y;

            int32_t rect[4];
            WIN32(SetRect, rect, x, y, x + speck_width, y + speck_height);

            int32_t to_x = x + offset_x;
            int32_t to_y = y + offset_y;
            switch (mode) {
            case 0:
                VCALL(dst, SURFACE_DRAW, picture, to_x, to_y, rect, 0, last);
                break;
            case 1:
                VCALL(dst, SURFACE_COPY_KEYED, picture, to_x, to_y, rect, 0, last);
                break;
            case 2:
                VCALL(dst, 0x20, picture, to_x, to_y, extra, rect, 0, last);
                break;
            case 3:
                VCALL(dst, 0x4c, picture, to_x, to_y, rect, 0, last);
                break;
            }
        }
    }

    return 0;
}

/* the part of the original's frame this uses */
typedef struct SpeckFrame {
    int32_t y;
    int32_t width;
    int32_t scaled_y;
    int32_t block_width;
    int32_t rect[4];
    int32_t unused_20;
    int32_t x;
    int32_t height;     /* starts as the source surface */
} SpeckFrame;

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

/* Draws random 4x2 specks of src over dst, more of them the further down and the later */
GAME_FN(0x54f410, CDECLCALL, uint32_t, Wipe_SpecksFromBottom,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100) {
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

    SpeckFrame *frame = (SpeckFrame *)guest_frame();
    frame->width = 0;
    frame->scaled_y = 0;
    frame->height = src;
    VCALL(src, SURFACE_GET_SIZE, &frame->width, &frame->height);
    int32_t height = frame->height;
    frame->y = 0;
    if (height <= 0)
        return 0;
    int32_t width = frame->width;

    for (int32_t y = 0; y < height;) {
        frame->x = 0;
        if (width > 0) {
            frame->scaled_y = y << 8;
            for (int32_t x = 0; x < width;) {
                int32_t roll = CALL(Rand_Next) & 0xff;
                if (roll <= frame->scaled_y / height + (progress * 2 - 0x100)) {
                    frame->block_width = 4;
                    int32_t left = x < 0 ? 0 : x;
                    int32_t top = y < 0 ? 0 : y;
                    int32_t block_width = left + 4 <= width ? 4 : width - left;
                    int32_t block_height = top + 2 <= height ? 2 : height - top;
                    WIN32(SetRect, frame->rect, left, top, left + block_width, top + block_height);
                    if (mode <= 3) {
                        int32_t to_x = left + offset_x;
                        int32_t to_y = top + offset_y;
                        DrawPart(mode, dst, src, to_x, to_y, frame->rect, extra, last);
                    }
                }
                x += 4;
                frame->x = x;
            }
        }
        y += 2;
        frame->y = y;
    }
    return 0;
}

/* one of four ways of drawing src onto dst, all or the part in rect */
static inline uint32_t SpecksSideways_DrawPart(uint32_t mode, uint32_t dst, uint32_t src, int32_t x, int32_t y, uint32_t *rect,
                         uint32_t extra, uint32_t last) {
    switch (mode) {
    case 0:
        return VCALL(dst, SURFACE_DRAW, src, x, y, rect, 0, last);
    case 1:
        return VCALL(dst, SURFACE_COPY_KEYED, src, x, y, rect, 0, last);
    case 2:
        return VCALL(dst, 0x20, src, x, y, extra, rect, 0, last);
    case 3:
        return VCALL(dst, 0x4c, src, x, y, rect, 0, last);
    }
    return 0;
}

/* Draws random 4x2 specks of src over dst, more of them towards the left and the later */
GAME_FN(0x54f6b0, CDECLCALL, uint32_t, Wipe_SpecksSideways,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return SpecksSideways_DrawPart(mode, dst, src, offset_x, offset_y, 0, extra, last);

    /* from here the width is kept in src's own slot */
    uint32_t source = src;
    int32_t height;
    uint32_t rect[4];
    VCALL(source, SURFACE_GET_SIZE, &src, &height);

    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < (int32_t)src; x += 4) {
            int32_t roll = CALL(Rand_Next) & 0xff;
            int32_t width = src;
            if (roll <= ((width - x - 1) << 8) / width + (progress * 2 - 0x100)) {
                int32_t left = x < 0 ? 0 : x;
                int32_t top = y < 0 ? 0 : y;
                int32_t block_width = left + 4 > width ? width - left : 4;
                int32_t block_height = top + 2 > height ? height - top : 2;
                WIN32(SetRect, rect, left, top, left + block_width, top + block_height);
                SpecksSideways_DrawPart(mode, dst, source, left + offset_x, top + offset_y, rect, extra, last);
            }
        }
    }
    return 0;
}

/* Draws random 4x2 specks of src over dst, more of them towards the right and the later */
GAME_FN(0x54f950, CDECLCALL, uint32_t, Wipe_RandomBlocks,
        (uint32_t dst, uint32_t src, int32_t offset_x, int32_t offset_y, int32_t progress, uint32_t mode,
         uint32_t extra, uint32_t last)) {
    if (progress <= 0)
        return 0;
    if (progress >= 0x100 && mode <= 3)
        return SpecksSideways_DrawPart(mode, dst, src, offset_x, offset_y, 0, extra, last);

    /* from here the width is kept in src's own slot */
    uint32_t source = src;
    int32_t height;
    uint32_t rect[4];
    VCALL(source, SURFACE_GET_SIZE, &src, &height);
    if (height <= 0)
        return 0;

    int32_t width = src;
    for (int32_t y = 0; y < height; y += 2) {
        for (int32_t x = 0; x < width; x += 4) {
            int32_t roll = CALL(Rand_Next) & 0xff;
            width = src;
            if (roll <= (x << 8) / width + (progress * 2 - 0x100)) {
                int32_t left = x < 0 ? 0 : x;
                int32_t top = y < 0 ? 0 : y;
                int32_t block_width = left + 4 > width ? width - left : 4;
                int32_t block_height = top + 2 > height ? height - top : 2;
                WIN32(SetRect, rect, left, top, left + block_width, top + block_height);
                SpecksSideways_DrawPart(mode, dst, source, left + offset_x, top + offset_y, rect, extra, last);
                width = src;
            }
        }
    }
    return 0;
}

/* Draws a square of src that grows from the middle with progress (0 to 0x100) */
GAME_FN(0x54fbf0, CDECLCALL, uint32_t, Wipe_GrowFromCenter,
        (uint32_t dst, uint32_t src, int32_t x, int32_t y, int32_t progress, uint32_t mode, uint32_t extra,
         uint32_t last)) {
    uint32_t picture = src;
    int32_t level = progress;

    if (level <= 0)
        return 0;

    if (level >= 0x100 && mode <= 3) {
        switch (mode) {
        case 0:
            return VCALL(dst, SURFACE_DRAW, picture, x, y, 0, 0, last);
        case 1:
            return VCALL(dst, SURFACE_COPY_KEYED, picture, x, y, 0, 0, last);
        case 2:
            return VCALL(dst, 0x20, picture, x, y, extra, 0, 0, last);
        case 3:
            return VCALL(dst, 0x4c, picture, x, y, 0, 0, last);
        }
    }

    /* the size goes into the progress and src slots, which keep their values if it writes nothing */
    VCALL(picture, SURFACE_GET_SIZE, &progress, &src);

    int32_t width = progress;
    int32_t height = src;
    int32_t reach = ((height > width ? height : width) * level) >> 8;

    int32_t half = reach >> 1;
    int32_t left = (width >> 1) - half;
    int32_t top = (height >> 1) - half;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;

    int32_t part_width = left + reach > width ? width - left : reach;
    int32_t part_height = reach + top > height ? height - top : reach;

    int32_t rect[4];
    WIN32(SetRect, rect, left, top, left + part_width, top + part_height);

    if (mode > 3)
        return 0;

    switch (mode) {
    case 0:
        VCALL(dst, SURFACE_DRAW, picture, left + x, top + y, rect, 0, last);
        break;
    case 1:
        VCALL(dst, SURFACE_COPY_KEYED, picture, left + x, top + y, rect, 0, last);
        break;
    case 2:
        VCALL(dst, 0x20, picture, left + x, top + y, extra, rect, 0, last);
        break;
    case 3:
        VCALL(dst, 0x4c, picture, left + x, top + y, rect, 0, last);
        break;
    }
    return 0;
}

/* scaled blit dispatch: direct through object vtable when scaling up, else clip a scaled RECT */
GAME_FN(0x54fe40, CDECLCALL, uint32_t, Wipe_GrowFromCorner,
        (uint32_t dst, uint32_t src, uint32_t x, uint32_t y,
         uint32_t scale, uint32_t corner, uint32_t extra, uint32_t flags)) {
    if ((int32_t)scale <= 0) {
        return 0;
    }

    if ((int32_t)scale >= 0x100 && corner <= 3u) {
        switch (corner) {
        case 0:
            return VCALL((void *)dst, 0x0c, src, x, y, 0u, 0u, flags);
        case 1:
            return VCALL((void *)dst, 0x08, src, x, y, 0u, 0u, flags);
        case 2:
            return VCALL((void *)dst, 0x20, src, x, y, extra, 0u, 0u, flags);
        case 3:
            return VCALL((void *)dst, 0x4c, src, x, y, 0u, 0u, flags);
        }
    }

    /* ask the source picture for its size; it stores width and height into scale and src */
    uint32_t picture = src;
    uint32_t zoom = scale;
    VCALL((void *)picture, 0x38, &scale, &src);

    int32_t width = (int32_t)scale;
    int32_t height = (int32_t)src;
    int32_t longest = (height > width) ? height : width;
    int32_t grow = (int32_t)((uint32_t)longest * zoom) >> 8;

    int32_t right = grow > width ? width : grow;
    int32_t bottom = grow > height ? height : grow;

    uint32_t rect[4];
    WIN32(SetRect, rect, 0u, 0u, (uint32_t)right, (uint32_t)bottom);

    if (corner > 3u) {
        return 0;
    }

    switch (corner) {
    case 0:
        VCALL((void *)dst, 0x0c, picture, x, y, rect, 0u, flags);
        return 0;
    case 1:
        VCALL((void *)dst, 0x08, picture, x, y, rect, 0u, flags);
        return 0;
    case 2:
        VCALL((void *)dst, 0x20, picture, x, y, extra, rect, 0u, flags);
        return 0;
    case 3:
        VCALL((void *)dst, 0x4c, picture, x, y, rect, 0u, flags);
        return 0;
    }
    return 0;
}
