#include "../decomp.h"

/* Tiled blit: queries the source object's size, walks 16-pixel cells whose visible height
 * comes from a noise table, and calls the blitter on dst. */
GAME_FN(0x55b6b0, CDECLCALL, uint32_t, Wipe_RandomBars,
        (uint32_t dst, uint32_t src, uint32_t dest_x, uint32_t dest_y, int32_t progress,
         uint32_t mode, uint32_t mode_arg, uint32_t flags)) {
    uint32_t dst_obj;
    uint8_t *frame;
    uint32_t vtbl;
    uint32_t noise;
    uint32_t noise_byte;
    uint32_t noise_index;
    uint32_t threshold;
    int32_t width;
    int32_t height;
    int32_t noise_row;
    int32_t cell_y;
    int32_t cell_x;
    int32_t size;
    int32_t top;
    int32_t draw_x;
    int32_t slice_w;
    int32_t right;
    int32_t bottom;
    int32_t draw_y;

    dst_obj = dst;

    if (progress <= 0) {
        return 0;
    }

    /* the wipe is over: draw the whole source in one call */
    if ((uint32_t)progress >= 0x100u && mode <= 3u) {
        vtbl = FIELD(uint32_t, (void *)dst_obj, 0);
        switch (mode) {
        case 0:
            return CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x0c), (void *)dst_obj,
                             src, dest_x, dest_y, 0u, 0u, flags);
        case 1:
            return CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x08), (void *)dst_obj,
                             src, dest_x, dest_y, 0u, 0u, flags);
        case 2:
            return CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x20), (void *)dst_obj,
                             src, dest_x, dest_y, mode_arg, 0u, 0u, flags);
        case 3:
            return CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x4c), (void *)dst_obj,
                             src, dest_x, dest_y, 0u, 0u, flags);
        }
    }

    frame = (uint8_t *)guest_frame();

    /* the source object reports its size into the frame scratch */
    vtbl = FIELD(uint32_t, (void *)src, 0);
    CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x38), (void *)src,
              (uint32_t)(frame + 0x04), (uint32_t)(frame + 0x0c));
    CALL(Wipe_EnsureTables);

    height = (int32_t)FIELD(uint32_t, frame, 0x0c);
    FIELD(uint32_t, frame, 0x10) = 0u;
    if (height <= 0) {
        return 0;
    }

    width = (int32_t)FIELD(uint32_t, frame, 0x04);
    FIELD(uint32_t, frame, 0x08) = 0u;

    for (;;) {
        FIELD(uint32_t, frame, 0x2c) = 0u;

        if (width > 0) {
            cell_x = 0;
            do {
                noise_row = (int32_t)FIELD(uint32_t, frame, 0x08);
                FIELD(uint32_t, frame, 0x14) = (uint32_t)noise_row;

                noise_index = (((uint32_t)(cell_x >> 3) + (uint32_t)noise_row) & 0xffu);
                noise = Wipe_Noise;
                noise_byte = (uint32_t)FIELD(uint8_t, (void *)noise, noise_index);

                threshold = (noise_byte >> 1) + (uint32_t)progress;
                size = (int32_t)((uint32_t)((int32_t)threshold >> 3) - 16u);

                if (size > 0) {
                    if (size > 16) {
                        size = 16;
                    }

                    top = (int32_t)FIELD(uint32_t, frame, 0x10);
                    FIELD(uint32_t, frame, 0x14) = 0x10u;

                    draw_x = cell_x;
                    if (draw_x < 0) {
                        draw_x = 0;
                    }

                    noise_row = (int32_t)FIELD(uint32_t, frame, 0x08);
                    if (noise_row < 0) {
                        top = 0;
                    }

                    if ((int32_t)((uint32_t)draw_x + 16u) <= width) {
                        slice_w = (int32_t)FIELD(uint32_t, frame, 0x14);
                    } else {
                        slice_w = (int32_t)((uint32_t)width - (uint32_t)draw_x);
                    }

                    if ((int32_t)((uint32_t)top + (uint32_t)size) <= height) {
                        bottom = (int32_t)((uint32_t)top + (uint32_t)size);
                    } else {
                        bottom = height;
                    }

                    right = (int32_t)((uint32_t)slice_w + (uint32_t)draw_x);

                    WIN32(SetRect,
                             (uint32_t)(frame + 0x18),
                             (uint32_t)draw_x,
                             (uint32_t)top,
                             (uint32_t)right,
                             (uint32_t)bottom);

                    if (mode <= 3u) {
                        vtbl = FIELD(uint32_t, (void *)dst_obj, 0);
                        draw_y = (int32_t)(((uint32_t)top - (uint32_t)size) + dest_y + 0x10u);

                        switch (mode) {
                        case 0:
                            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x0c), (void *)dst_obj,
                                      src, (uint32_t)draw_x + dest_x, draw_y,
                                      (uint32_t)(frame + 0x18), 0u, flags);
                            break;
                        case 1:
                            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x08), (void *)dst_obj,
                                      src, (uint32_t)draw_x + dest_x, draw_y,
                                      (uint32_t)(frame + 0x18), 0u, flags);
                            break;
                        case 2:
                            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x20), (void *)dst_obj,
                                      src, (uint32_t)draw_x + dest_x, draw_y, mode_arg,
                                      (uint32_t)(frame + 0x18), 0u, flags);
                            break;
                        case 3:
                            CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0x4c), (void *)dst_obj,
                                      src, (uint32_t)draw_x + dest_x, draw_y,
                                      (uint32_t)(frame + 0x18), 0u, flags);
                            break;
                        }
                    }
                }

                width = (int32_t)FIELD(uint32_t, frame, 0x04);
                cell_x = (int32_t)(FIELD(uint32_t, frame, 0x2c) + 16u);
                FIELD(uint32_t, frame, 0x2c) = (uint32_t)cell_x;
            } while (cell_x < width);
        }

        cell_y = (int32_t)(FIELD(uint32_t, frame, 0x10) + 16u);
        noise_row = (int32_t)(FIELD(uint32_t, frame, 0x08) + 0xd0u);
        height = (int32_t)FIELD(uint32_t, frame, 0x0c);

        FIELD(uint32_t, frame, 0x10) = (uint32_t)cell_y;
        FIELD(uint32_t, frame, 0x08) = (uint32_t)noise_row;

        if (!(cell_y < height)) {
            break;
        }
    }

    return 0;
}
