#include "../types/surface.h"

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
