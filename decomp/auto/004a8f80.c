#include "../types/display.h"

/* Blits the back-buffer surface (optionally clipped to a rect, with a scroll offset) to the primary surface */
GAME_FN(0x4a8f80, THISCALL, uint32_t, Display_Present, (Display *self, int32_t *rc)) {
#define SCREEN_FN(com, slot) (*(uint32_t **)(com))[slot]
    int32_t menu_bias = 0;
    int32_t src_rect[4], dst_rect[4], screen_point[2];
    int32_t band_top[4], band_left[4], band_right[4], band_bottom[4], screen_rect[4];
    uint32_t blt_fx[25];
    uint32_t frame, screen, frame_com;
    int32_t i, top;

    if (self->menu_shown != 0) menu_bias = self->menu_height;
    screen = CALL(Surface_GetDirectDraw, &self->primary);
    if (screen == 0) return 0;
    if (self->primary.format == PIXELS_PALETTE) {
        frame = (uint32_t)&self->staging;
        CALL(Surface_BlitConvert, frame, &self->back, 0, 0, 0, 0, 0);
    } else {
        frame = (uint32_t)&self->back;
    }
    frame_com = CALL(Surface_GetDirectDraw, frame);
    if (frame_com == 0) return 0;
    WIN32(SetRect, src_rect, 0, menu_bias, self->width, self->height);
    if (rc != 0 && (rc[3] | rc[2] | rc[1] | rc[0]) == 0) return (uint32_t)rc[0];
    if (self->scroll_x == 0 && self->scroll_y == 0) {
        if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
            if (rc != 0) {
                src_rect[0] = rc[0]; src_rect[1] = rc[1]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
                if (rc[1] < menu_bias) src_rect[1] = menu_bias;
            }
            return CALL_STD(SCREEN_FN(screen, 7), screen, src_rect[0], src_rect[1], frame_com, src_rect, 0x10);
        }
        screen_point[0] = 0; screen_point[1] = 0;
        WIN32(ClientToScreen, self->window, screen_point);
        if (rc != 0) {
            src_rect[0] = rc[0]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
            src_rect[1] = rc[1];
            if (rc[1] < menu_bias) src_rect[1] = menu_bias;
        }
        dst_rect[0] = src_rect[0]; dst_rect[1] = src_rect[1]; dst_rect[2] = src_rect[2]; dst_rect[3] = src_rect[3];
        WIN32(OffsetRect, dst_rect, screen_point[0], screen_point[1]);
        return CALL_STD(SCREEN_FN(screen, 5), screen, dst_rect, frame_com, src_rect, 0x1000000, 0);
    }
    if (rc == 0) {
        int32_t shift;
        WIN32(SetRect, dst_rect, 0, menu_bias, self->width, self->height);
        shift = self->scroll_x;
        if (shift > 0) {
            src_rect[2] = src_rect[2] - shift;
            dst_rect[0] = dst_rect[0] + shift;
        } else {
            src_rect[0] = src_rect[0] - shift;
            dst_rect[2] = dst_rect[2] + shift;
        }
        shift = self->scroll_y;
        if (shift > 0) {
            src_rect[3] = src_rect[3] - shift;
            dst_rect[1] = dst_rect[1] + shift;
        } else {
            src_rect[1] = src_rect[1] - shift;
            dst_rect[3] = dst_rect[3] + shift;
        }
        top = dst_rect[1];
        if (menu_bias != 0 && dst_rect[1] > 0) top = menu_bias;
        for (i = 0; i < 25; i++) blt_fx[i] = 0;
        blt_fx[0] = 100;                                /* DDBLTFX dwSize */
        blt_fx[20] = CALL(Surface_GetFillColor, frame); /* dwFillColor */
        WIN32(SetRect, band_top, 0, menu_bias, self->width, top);
        WIN32(SetRect, band_left, 0, dst_rect[1], dst_rect[0], dst_rect[3]);
        WIN32(SetRect, band_right, dst_rect[2], dst_rect[1], self->width, dst_rect[3]);
        WIN32(SetRect, band_bottom, 0, dst_rect[3], self->width, self->height);
        if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
            CALL_STD(SCREEN_FN(screen, 5), screen, band_top, 0, 0, 0x1000400, blt_fx);
            CALL_STD(SCREEN_FN(screen, 7), screen, dst_rect[0], dst_rect[1], frame_com, src_rect, 0x10);
            CALL_STD(SCREEN_FN(screen, 5), screen, band_left, 0, 0, 0x1000400, blt_fx);
            CALL_STD(SCREEN_FN(screen, 5), screen, band_right, 0, 0, 0x1000400, blt_fx);
            return CALL_STD(SCREEN_FN(screen, 5), screen, band_bottom, 0, 0, 0x1000400, blt_fx);
        }
        screen_point[0] = 0; screen_point[1] = 0;
        WIN32(ClientToScreen, self->window, screen_point);
        WIN32(OffsetRect, band_top, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_top, 0, 0, 0x1000400, blt_fx);
        screen_rect[0] = dst_rect[0]; screen_rect[1] = dst_rect[1]; screen_rect[2] = dst_rect[2]; screen_rect[3] = dst_rect[3];
        WIN32(OffsetRect, screen_rect, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, screen_rect, frame_com, src_rect, 0x1000000, 0);
        WIN32(OffsetRect, band_left, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_left, 0, 0, 0x1000400, blt_fx);
        WIN32(OffsetRect, band_right, screen_point[0], screen_point[1]);
        CALL_STD(SCREEN_FN(screen, 5), screen, band_right, 0, 0, 0x1000400, blt_fx);
        WIN32(OffsetRect, band_bottom, screen_point[0], screen_point[1]);
        return CALL_STD(SCREEN_FN(screen, 5), screen, band_bottom, 0, 0, 0x1000400, blt_fx);
    }
    src_rect[0] = rc[0]; src_rect[1] = rc[1]; src_rect[2] = rc[2]; src_rect[3] = rc[3];
    dst_rect[0] = rc[0]; dst_rect[1] = rc[1]; dst_rect[2] = rc[2]; dst_rect[3] = rc[3];
    if ((uint8_t)CALL(Window_GetFullscreen) != 0) {
        int32_t x = self->scroll_x;
        int32_t y = self->scroll_y;
        int32_t right, bottom, d;
        WIN32(SetRect, screen_rect, 0, menu_bias, self->width, self->height);
        right = x - src_rect[0] + src_rect[2];
        bottom = y - src_rect[1] + src_rect[3];
        if (right < screen_rect[0]) return (uint32_t)right;
        if (bottom < screen_rect[1]) return (uint32_t)right;
        if (x >= screen_rect[2]) return (uint32_t)right;
        if (y >= screen_rect[3]) return (uint32_t)right;
        d = screen_rect[0] - x;
        if (d > 0) { src_rect[0] += d; x = screen_rect[0]; }
        d = screen_rect[1] - y;
        if (d > 0) { src_rect[1] += d; y = screen_rect[1]; }
        right -= screen_rect[2];
        if (right > 0) src_rect[2] -= right;
        bottom -= screen_rect[3];
        if (bottom > 0) src_rect[3] -= bottom;
        if (src_rect[2] <= src_rect[0]) return (uint32_t)src_rect[0];
        if (src_rect[3] <= src_rect[1]) return (uint32_t)src_rect[3];
        return CALL_STD(SCREEN_FN(screen, 7), screen, x, y, frame_com, src_rect, 0x10);
    }
    WIN32(OffsetRect, dst_rect, self->scroll_x, self->scroll_y);
    if (menu_bias != 0) {
        int32_t old_top = dst_rect[1];
        if (menu_bias > old_top) {
            dst_rect[1] = menu_bias;
            src_rect[1] = src_rect[1] + (menu_bias - old_top);
        }
    }
    screen_point[0] = 0; screen_point[1] = 0;
    WIN32(ClientToScreen, self->window, screen_point);
    WIN32(OffsetRect, dst_rect, screen_point[0], screen_point[1]);
    return CALL_STD(SCREEN_FN(screen, 5), screen, dst_rect, frame_com, src_rect, 0x1000000, 0);
#undef SCREEN_FN
}
