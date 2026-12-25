#include "../pictures.h"
#include "../types/surface.h"

/* the effect's own fields, whose layout is not worked out yet */
#define SELF(off) FIELD(int, self, off)
/* an entry of the table the effect points at: the thousands are a count, the rest an offset in pixels */
#define SPLIT(n) FIELD(int, FIELD(uint32_t, self, 0x2c), (n) * 4)

/* draws a card being picked out of the row: it spins and drifts to its place, a shimmering strip
 * unfolds under it, then a seal stamps on top */
GAME_FN(0x4584c0, THISCALL, void, BoardEffect_Draw, (uint8_t *self, uint32_t dst))
{
    SELF(0x10) += 4;
    if (SELF(0x10) < 0) return;
    int end = CALL(BoardEffect_GetEndTime, self);
    int x = SELF(0x1c), y = SELF(0x20);
    if (self[0x18]) {
        int tick = SELF(0x10);
        int spin = (tick < 0x40 ? 0x40 : tick > 0x100 ? 0x100 : tick) - 0x40;
        x = ((0xc0 - spin) * x + (SELF(0x14) + 2) * 100 * spin) / 0xc0;
        y = ((0xc0 - spin) * y + spin * 300) / 0xc0 + ((EASE(tick * 8 - 0x80) << 3) >> 16);
    }

    uint8_t *list = self + 0x24;
    int cols = SPLIT(1) / 1000, w, h, i = 0;
    uint32_t pic = picture(list, &i);
    PICTURE_SIZE(pic, &w, &h);
    int card_w = w / cols;
    int tick = SELF(0x10);
    int frame = tick / 4 / 2 % cols;
    int grow = tick < 0x40 ? tick * 4 : 0x100;
    int fade = tick > end ? (end - tick) * 4 + 0x100 : grow;
    struct rect part = { frame * card_w, 0, (frame + 1) * card_w, h };
    int size[2] = { (grow * card_w) >> 8, (grow * h) >> 8 };
    int off = SPLIT(1) % 1000;
    int top = y - size[1] / 2 - off;
    i = 0;
    pic = picture(list, &i);
    DRAW_FADED(dst, pic, x - size[0] / 2, top, fade, &part, size);

    if (SELF(0x10) >= 0x40) {
        int band_t = SELF(0x10) - 0x40, band_w, band_h, seal_w, seal_h;
        uint8_t *canvas = self + 0xb0;
        i = 3;
        pic = picture(list, &i);
        PICTURE_SIZE(pic, &band_w, &band_h);
        int band_frame_w = band_w / (SPLIT(7) / 1000);
        i = 4;
        pic = picture(list, &i);
        PICTURE_SIZE(pic, &seal_w, &seal_h);
        i = 4;
        pic = picture(list, &i);
        CALL(Surface_BlitConvert, canvas, pic, SELF(0x10) % seal_w, 0, 0, 0, 0);
        i = 4;
        pic = picture(list, &i);
        CALL(Surface_BlitConvert, canvas, pic, SELF(0x10) % seal_w - seal_w, 0, 0, 0, 0);

        int glint = SELF(0x10) / 4 / 2 % (SPLIT(5) / 1000);
        struct rect cell = { glint * band_frame_w, 0, (glint + 1) * band_frame_w, band_h };
        i = 2;
        pic = picture(list, &i);
        CALL_THIS(VIRTUAL(canvas, 0x4c), canvas, pic, 0, 0, &cell, 0, 0);
        cell = (struct rect){ SELF(0x14) * band_frame_w, 0, (SELF(0x14) + 1) * band_frame_w, band_h };
        i = 3;
        pic = picture(list, &i);
        CALL_THIS(VIRTUAL(canvas, SURFACE_ALPHA_FROM_BLUE), canvas, pic, 0, 0xff, 0, 0xff, 0, 0, &cell, 0, 0);

        if (band_t < 0x80) {
            int sway = 0x10 - band_t / 8;
            int strip_w = (band_frame_w * band_t * 2) >> 8;
            struct rect line = { 0, 0, band_frame_w, 1 };
            int stretch[2] = { strip_w, 1 };
            int left = x - strip_w / 2;
            int line_y = SPLIT(7) % 1000 + top;
            for (int row = 0; row < band_h; row++) {
                line.top = row;
                line.bottom = row + 1;
                CALL_THIS(VIRTUAL(dst, 0x4c), dst, canvas,
                          left + ((EASE(band_t * 8 - 0x80 + row * 0x10) * sway) >> 16), line_y + row, &line, stretch, 0);
            }
        } else {
            int alpha = SELF(0x10) > end ? (end - SELF(0x10)) * 4 + 0x100 : 0x100;
            DRAW_FADED(dst, canvas, x - band_frame_w / 2, SPLIT(7) % 1000 + top, alpha, 0, 0);
        }
    }

    if (SELF(0x10) >= 0x20) {
        static const int blink[4] = { 2, 3, 4, 3 };
        int step = (SELF(0x10) - 0x20) / 4;
        int count = SPLIT(3) / 1000;
        int mark_w, mark_h;
        i = 1;
        pic = picture(list, &i);
        PICTURE_SIZE(pic, &mark_w, &mark_h);
        int mark_frame_w = mark_w / count;
        int alpha = SELF(0x10) > end ? (end - SELF(0x10)) * 4 + 0x100 : 0x100;
        int face = step < 8 ? step / 4 : blink[step % 4];
        struct rect mark = { face * mark_frame_w, 0, (face + 1) * mark_frame_w, mark_h };
        int slide = step < 8 ? 8 - step : 0;
        int offset_y = SPLIT(3) % 1000;
        i = 1;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - mark_frame_w / 2, offset_y + slide + top, alpha, &mark, 0);
    }
    FIELD(uint8_t, self, 4) = SELF(0x10) < end + 0x40;
}
