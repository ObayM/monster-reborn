#include "../types/duel.h"
#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../types/match.h"
#include "../pictures.h"

static uint32_t prize_picture(uint8_t *list, int frame)
{
    return picture(list, &frame);
}

/* the result screen: the title comes in one of three ways as time goes on, then one, two or three columns show
 * the prizes with sparks, and last the two buttons slide up */
GAME_FN(0x445a10, THISCALL, void, Prize_Draw, (uint8_t *self, uint32_t dst))
{
#define PUT(pic, x, y) CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x, y, 0, 0, 0)
#define PLAIN(pic, x, y) CALL_THIS(VIRTUAL(dst, 0xc), dst, pic, x, y, 0, 0, 0)
    int limit = (((Prize *)self)->count + 4) * 0x100;
    if (FIELD(int, self, 0x14)) {
        FIELD(int, self, 0x14) -= 8;
        if (!FIELD(int, self, 0x14)) {
            CALL(Prize_PickCards, self);
            CALL(Prize_InitCardList, self);
            self[0x3c] = 0;
        }
    } else if (FIELD(int, self, 0x10) != limit) FIELD(int, self, 0x10) += 8;

    int t = FIELD(int, self, 0x10), slide = 0;
    if (t < 0) return;
    if (self[0x3c] && t >= limit) {
        slide = 0x100;
        if ((t - limit) * 4 <= 0x100) slide = (t - limit) * 4;
    }
    if (t == 8) CALL(Sound_Play, 0x2000000d, 0);

    uint8_t *list = self + 0x4d8, *title = self + 0x3d8;
    int w, h;
    PICTURE_SIZE((uint32_t)title, &w, &h);
    int x = 0x190 - w / 2, two = ((Prize *)self)->count != 1;
    int y = FIELD(int, FIELD(uint32_t, self, 0x4e0), two * 24 + 4) - h / 2;
#define KIND_FRAME(n) ((((Prize *)self)->count != 1) * 3 + (n))
    if (t <= 0x80) {
        uint32_t pic = prize_picture(list, two * 3);
        CALL(Wipe_RippleWide, dst, pic, x, y, t * 2, 3, 0xff, 0);
    } else if (t < 0x100) {
        int u = t - 0x80;
        uint32_t pic = prize_picture(list, two * 3 + 1);
        PUT(pic, x, y);
        pic = prize_picture(list, KIND_FRAME(0));
        DRAW_FADED(dst, pic, x, y, (0x80 - u) * 2, 0, 0);
    } else if (t < 0x200) {
        int u = t - 0x100;
        uint32_t pic = prize_picture(list, two * 3 + 2);
        int pw, ph;
        PICTURE_SIZE(pic, &pw, &ph);
        CALL(Surface_FillRect, title, 0);
        pic = prize_picture(list, 6);
        CALL(Surface_BlitConvert, title, pic, (pw + w) * u / 256 - pw, 0, 0, 0, 0);
        pic = prize_picture(list, KIND_FRAME(2));
        CALL_THIS(VIRTUAL(title, 0x94), title, pic, 0, 0xff, 0, 0xff, 0);
        pic = prize_picture(list, KIND_FRAME(1));
        PUT(pic, x, y);
        CALL_THIS(VIRTUAL(dst, 0xa0), dst, title, x, y, 0, 0, 0);
    } else if (FIELD(int, self, 0x14)) {
        uint32_t pic = prize_picture(list, two * 3 + 1);
        DRAW_FADED(dst, pic, x, y - 50, FIELD(int, self, 0x14) * 4, 0, 0);
    } else {
        uint32_t pic = prize_picture(list, two * 3 + 1);
        PUT(pic, x, y - slide * 50 / 256);
    }

    int column[3] = { 160, 400, 640 };
    for (int k = 0; k < ((Prize *)self)->count; k++) {
        int cx = ((Prize *)self)->count == 1 ? 400 : column[k];
        int now = FIELD(int, self, 0x10), cy = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x4c);
        int id = FIELD(int, self, 0x20 + k * 4), t1 = now - k * 0x100, t2 = now - k * 0x40;
        if (t2 <= 0x80) continue;
        if (t2 < 0x100) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight, alpha = (t2 - 0x80) * 2;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, 0);
            CALL_THIS(VIRTUAL(dst, 0x18), dst, pic, cx - gw / 2, cy - gh / 2, alpha, 0, 0, 0);
        } else if (t1 <= 0x180) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, 0);
            PLAIN(pic, cx - gw / 2, cy - gh / 2);
        } else if (t1 <= 0x200) {
            /* the card turns over: the back, then its own face */
            int turn = t1 * 2 - 0x300;
            int gw = CardArt_FullWidth, shown = (EASE(turn) * gw) >> 16;
            int size[2] = { __builtin_abs(shown), CardArt_FullHeight };
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, turn < 0x80 ? 0 : id);
            DRAW_PART(dst, pic, cx - size[0] / 2, cy - size[1] / 2, 0, size);
        } else if (t1 <= 0x300) {
            /* its name comes out from under it */
            int u = t1 - 0x200;
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight, hx, hy;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            hy = gh / 2;
            hx = gw / 2;
            int left = cx - hx, top = cy - hy;
            PLAIN(pic, left, top);
            pic = prize_picture(list, 8);
            int sw, sh;
            PICTURE_SIZE(pic, &sw, &sh);
            int clip[4] = { left, top, hx + cx, hy + cy };
            pic = prize_picture(list, 8);
            CALL_THIS(VIRTUAL(dst, 0xa0), dst, pic, (gw + sw) * u / 256 - hx - sw + cx, top, 0, 0, clip);
        } else if (FIELD(int, self, 0x14)) {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            int drop = ((0x10000 - EASE(FIELD(int, self, 0x14) * 2 - 0x80)) * 600) >> 16;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            PLAIN(pic, cx - gw / 2, drop - gh / 2 + cy - 90);
        } else {
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t pic = prize_picture((uint8_t *)CardArt_FullList, id);
            int rise = -(gh / 2) - slide * 90 / 256, top = cy + rise;
            PLAIN(pic, cx - gw / 2, top);
            if ((uint16_t)CALL(Language_Get) != 1)
                CALL_THIS(VIRTUAL(dst, 0x50), dst, self + 0x40 + k * 0xdc, cx, top - 16, 0, 0x100);
        }
    }

    for (int k = 0; k < ((Prize *)self)->count; k++) {
        if (!FIELD(uint32_t, self, 0x2c + k * 4)) continue;
        int t1 = FIELD(int, self, 0x10) - k * 0x100;
        int cx = ((Prize *)self)->count == 1 ? 400 : column[k];
        int cy = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x4c);
        if (t1 > 0x300 && t1 <= 0x500) {
            /* the "new" mark: comes in from the left, flashes, then shrinks to where it stays */
            uint8_t *mark = self + 0x458;
            int bw, bh, pw, ph, a = t1 & 0xff;
            PICTURE_SIZE((uint32_t)mark, &bw, &bh);
            uint32_t pic = prize_picture(list, 0xb);
            PICTURE_SIZE(pic, &pw, &ph);
            int gone = (0x100 - a) * pw / 256;
            pic = prize_picture(list, 0xb);
            CALL(Surface_BlitConvert, mark, pic, -gone, 0, 0, 0, 0);
            if (pw - gone < bw) {
                pic = prize_picture(list, 0xb);
                CALL(Surface_BlitConvert, mark, pic, pw - gone, 0, 0, 0, 0);
            }
            pic = prize_picture(list, 0xa);
            CALL_THIS(VIRTUAL(mark, 0x94), mark, pic, 0, 0xff, 0, 0xff, 0);
            int size[2] = { bw, bh };
            if (t1 > 0x480) {
                size[0] = (a - 0x40) * bw / 64;
                size[1] = (a - 0x40) * bh / 64;
            }
            int glow = EASE(a - 0x80) >> 8, alpha = 0xff;
            if (t1 > 0x380 && t1 < 0x480) glow = 0xff;
            else if (glow <= 0xff) alpha = glow;
            pic = prize_picture(list, 9);
            CALL_THIS(VIRTUAL(dst, 0x10), dst, pic, cx - size[0] / 2, cy - size[1] / 2, alpha, 0, size, 0);
            DRAW_FADED(dst, (uint32_t)mark, cx - size[0] / 2, cy - size[1] / 2, glow > 0xff ? 0xff : glow, 0, size);
        }
        if (t1 >= 0x280 && t1 < 0x300 && !((t1 - 0x280) % 16)) {
            /* a spark somewhere on the card */
            int gw = CardArt_FullWidth, gh = CardArt_FullHeight;
            uint32_t sx = gw ? (uint32_t)CALL(Random_Next, ADDR(Rand_Twister)) % (uint32_t)gw : 0;
            int at_x = sx - gw / 2 + cx;
            uint32_t sy = gh ? (uint32_t)CALL(Random_Next, ADDR(Rand_Twister)) % (uint32_t)gh : 0;
            int at_y = sy - gh / 2 + cy;
            uint32_t pic = prize_picture(list, 7);
            uint8_t *spark = self + 0x2d4 + (t1 - 0x280) / 16 % 8 * 0x20;
            FIELD(int, spark, 0x10) = at_x;
            FIELD(uint32_t, spark, 0x1c) = pic;
            FIELD(int, spark, 0x14) = at_y;
            FIELD(uint32_t, spark, 0x18) = 0;
            spark[4] = 1;
        }
    }

    if (FIELD(int, self, 0x10) == limit
        && ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))) {
        if (self[0x3c]) {
            CALL(Sound_Play, 0x10000001, 0);
            FIELD(int, self, 0x10) += 8;
        } else {
            CALL(Prize_SaveCards, self);
            self[0x18] = 0;
        }
    }
    if (!self[0x3c]) return;
    int after = FIELD(int, self, 0x10);
    if (after <= limit) return;
    if (FIELD(int, self, 0x14)) slide = FIELD(int, self, 0x14) * 4;
    else if (after == limit + 0x40) CALL(Prize_PointAtButton, self, 0);

    int mx, my;
    VCALL(Mouse_Object, 4, &mx, &my);
    uint8_t held = VCALL(Mouse_Object, 0xc);
    int place = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x64);
    int left = place / 1000, top = 600 - (600 - place % 1000) * slide / 256;
    uint32_t pic = prize_picture(list, 0xc);
    PUT(pic, left, top);
    if (slide != 0x100) return;

    int choice = -1;
    for (int k = 0; k < 2; k++) {
        int at = FIELD(int, FIELD(uint32_t, self, 0x4e0), 0x6c + k * 0x10), bw, bh;
        pic = prize_picture(list, 0xd + k * 2);
        PICTURE_SIZE(pic, &bw, &bh);
        int bx = left + at / 1000, by = top + at % 1000;
        if (mx >= bx && mx < bw + left + at / 1000 && my >= by && my < bh + top + at % 1000) {
            pic = prize_picture(list, held + 0xd + k * 2);
            PUT(pic, bx, by);
            if ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_RELEASED2) || (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))
                choice = k;
        }
    }
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_LEFT)) CALL(Prize_PointAtButton, self, 0);
    else if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_RIGHT)) CALL(Prize_PointAtButton, self, 1);
    if ((uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CANCEL)) choice = 1;
    if (choice == 0) {
        FIELD(int, self, 0x14) = 0x40;
        CALL(Audio_FadeOutMusic, 8);
    } else if (choice == 1) {
        CALL(Prize_SaveCards, self);
        self[0x18] = 0;
    }
}
