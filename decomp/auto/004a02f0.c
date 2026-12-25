#include "../types/surface.h"

static uint32_t asr1(uint32_t value) {
    return (value >> 1) | (value & 0x80000000u);
}

static uint32_t asr16(uint32_t value) {
    return (value >> 16) | ((value & 0x80000000u) ? 0xffff0000u : 0u);
}

/* words of the frame: the size, this, the four corners, then the arguments (some are reused) */
enum {
    WIDTH = 4, HEIGHT, SELF,
    SOURCE = 16, RECT, X_SINE, Y, ANGLE, SCALE_COSINE, MODE_LEFT, LAST,
};

/* Draws source scaled and turned around an anchor picked by mode (a corner, the middle). */
GAME_FN(0x4a02f0, THISCALL, uint32_t, Canvas_DrawRotatedKeyed,
        (uint32_t self, uint32_t a_source, uint32_t a_rect, uint32_t a_x, uint32_t a_y, uint32_t a_angle,
         uint32_t a_scale, uint32_t a_mode, uint32_t a_last)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    uint32_t *corners = slot + 7;   /* x, y of each, going round from the top left */
    uint32_t rect = slot[RECT];
    uint32_t width;

    slot[SELF] = self;
    uint32_t source = slot[SOURCE];

    if (rect == 0) {
        VCALL(source, SURFACE_GET_SIZE, (uint32_t)&slot[WIDTH], (uint32_t)&slot[HEIGHT]);
        width = slot[WIDTH];
    } else {
        uint32_t far_x = FIELD(uint32_t, rect, 0x08);
        uint32_t left = FIELD(uint32_t, rect, 0x00);
        uint32_t far_y = FIELD(uint32_t, rect, 0x0c);
        uint32_t top = FIELD(uint32_t, rect, 0x04);
        uint32_t height = far_y - top;
        width = far_x - left;
        slot[WIDTH] = width;
        slot[HEIGHT] = height;
    }

    {
        uint32_t scale = slot[SCALE_COSINE];
        uint32_t scaled_width = WIN32(MulDiv, width, scale, 0x10000);
        uint32_t height = slot[HEIGHT];
        uint32_t scaled_height = WIN32(MulDiv, height, scale, 0x10000);
        uint32_t mode = slot[MODE_LEFT];
        uint32_t pivot_x;
        uint32_t pivot_y;

        switch (mode) {
        case 0:
            pivot_x = 0;
            pivot_y = 0;
            break;
        case 1:
            pivot_x = scaled_width;
            pivot_y = 0;
            break;
        case 2:
            pivot_x = 0;
            pivot_y = scaled_height;
            break;
        case 3:
            pivot_x = scaled_width;
            pivot_y = scaled_height;
            break;
        case 4:
            pivot_x = asr1(scaled_width);
            pivot_y = asr1(scaled_height);
            break;
        default:
            pivot_x = slot[RECT];
            pivot_y = slot[RECT];
            break;
        }

        {
            uint32_t y = slot[Y];
            uint32_t x = slot[X_SINE];
            uint32_t bottom = scaled_height + y;
            uint32_t center_x = pivot_x + x;
            uint32_t right;
            uint32_t center_y;
            uint8_t ready;

            corners[0] = x;
            right = scaled_width + x;
            corners[4] = x;

            ready = Canvas_CosinesBReady;
            corners[5] = bottom;
            corners[7] = bottom;
            center_y = pivot_y + y;
            corners[1] = y;
            corners[2] = right;
            corners[3] = y;
            corners[6] = right;

            if ((ready & 1u) == 0) {
                Canvas_CosinesBReady = (uint8_t)(ready | 1u);
                CALL(Cosines_Init, 0x5f3532);
                CALL(Exit_Register, AT_Canvas_DoNothing1);
            }

            {
                uint32_t angle = slot[ANGLE];
                uint32_t sine_at;
                uint32_t cosine_at;
                uint32_t sine;
                uint32_t cosine;

                slot[MODE_LEFT] = 4;
                angle = 0u - angle;
                sine_at = (angle - 0x80u) & 0x1ffu;
                cosine_at = angle & 0x1ffu;
                sine = ((uint32_t *)&GAME_VAR(uint32_t, ADDR(Math_Cosines)))[sine_at];
                cosine = ((uint32_t *)&GAME_VAR(uint32_t, ADDR(Math_Cosines)))[cosine_at];
                slot[X_SINE] = sine;
                slot[SCALE_COSINE] = cosine;

                {
                    uint32_t *corner = &corners[1];
                    uint32_t sine_now = slot[X_SINE];

                    for (;;) {
                        uint32_t dx = corner[-1];
                        uint32_t dy = corner[0];
                        uint32_t cosine_now = slot[SCALE_COSINE];
                        uint32_t turned_x;
                        uint32_t sine_next;
                        uint32_t turned_y;
                        uint32_t left_to_turn;

                        dx -= center_x;
                        dy -= center_y;

                        turned_x = cosine_now * dx - sine_now * dy;
                        sine_next = slot[X_SINE];
                        turned_x = asr16(turned_x);
                        turned_x += center_x;
                        corner[-1] = turned_x;

                        turned_y = cosine_now * dy;
                        corner += 2;
                        turned_y += sine_next * dx;
                        left_to_turn = slot[MODE_LEFT];
                        turned_y = asr16(turned_y);
                        turned_y += center_y;
                        left_to_turn--;
                        corner[-2] = turned_y;
                        slot[MODE_LEFT] = left_to_turn;
                        sine_now = sine_next;
                        if (left_to_turn == 0) {
                            break;
                        }
                    }
                }

                {
                    uint32_t last = slot[LAST];
                    uint32_t canvas = slot[SELF];
                    uint32_t vtbl = FIELD(uint32_t, (void *)(uintptr_t)canvas, 0);
                    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0xa0);
                    uint32_t part = slot[RECT];
                    uint32_t from = slot[SOURCE];

                    return CALL_THIS(fn, canvas, from, part, corners, last);
                }
            }
        }
    }
}
