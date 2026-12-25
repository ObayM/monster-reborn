#include "../pictures.h"

static uint32_t picture_at(uint8_t *list, int i) { return picture(list, &i); }

/* draws the cards dealt out one by one: each flies spinning to its spot in the row and lands, with sparkles for the marked side */
GAME_FN(0x457520, THISCALL, void, DrawDeal_457520, (uint8_t *self, uint32_t dst))
{
    uint8_t *list = self + 0x28;
    int base = FIELD(int, self, 0x10) - (FIELD(int, self, 0x14) + 4) * 0x80, w, h;
    uint32_t pic = picture_at(list, 0);
    PICTURE_SIZE(pic, &w, &h);
    w /= FIELD(int, FIELD(uint32_t, self, 0x30), 4);

    guest_shift(-4);
    for (int k = 0; k < FIELD(int, self, 0x14); k++) {
        int t = FIELD(int, self, 0x10) - k * 0x80, side = (FIELD(int, self, 0x18) >> (k & 31)) & 1;
        int ease = t >= 0 && t < 0x100 ? EASE(t - 0x80) >> 7 : 0;
        int scale = ease / 2 + 0x100, x, y;

        if (t == 0) CALL(Sound_Play, 0x1000001d, 0);
        if (t < 0) {
            y = FIELD(int, self, 0x24);
            x = FIELD(int, self, 0x20);
        } else if (t <= 0x100) {
            int target = (100 - FIELD(int, self, 0x14) * 100) / 2 + k * 100 + GAME_VAR(int, 0x5db570);
            x = (FIELD(int, self, 0x20) * (0x100 - t) + target * t) / 256;
            y = (FIELD(int, self, 0x24) * (0x100 - t) + 300 * t) / 256;
        } else {
            y = 300;
            x = (100 - FIELD(int, self, 0x14) * 100) / 2 + k * 100 + GAME_VAR(int, 0x5db570);
        }

        if (t > 0 && t < 0x100) {
            static const int spin[14] = { 1, 2, 3, 3, 2, 1, 0, 1, 2, 3, 3, 2, 1, 0 };
            int n = FIELD(int, FIELD(uint32_t, self, 0x30), 4);
            int frame = ((side ? n * 5 : n / 2 + n * 4) * t / 256 + 6) % n;
            int fw, fh;

            pic = picture_at(list, 1);
            PICTURE_SIZE(pic, &fw, &fh);
            fw /= FIELD(int, FIELD(uint32_t, self, 0x30), 0xc);
            int lift = ease * 25 / 256;
            struct rect glow = { spin[frame] * fw, 0, (spin[frame] + 1) * fw, fh };
            pic = picture_at(list, 1);
            CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x + lift - fw / 2, y + lift - fh / 2, &glow, 0, 0);

            int sink = ease * -50 / 256;
            struct rect card = { frame * w, 0, (frame + 1) * w, h };
            int size[2] = { scale * w / 256, scale * h / 256 };
            pic = picture_at(list, 0);
            CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, x - size[0] / 2, y + sink - size[0] / 2, &card, size, 0);
        } else if (t > -0x80) {
            int alpha = 0x100, fw, fh;
            if (t < -0x40) alpha = t * 4 + 0x200;
            else if (base > -0x40) alpha = base * -4;

            pic = picture_at(list, 1);
            PICTURE_SIZE(pic, &fw, &fh);
            fw /= FIELD(int, FIELD(uint32_t, self, 0x30), 0xc);
            struct rect shadow = { 0, 0, fw, fh };
            pic = picture_at(list, 1);
            DRAW_FADED(dst, pic, x - fw / 2 + 1, y - fw / 2 + 1, alpha, &shadow, 0);

            int frame = t > 0 && !side ? 13 : 6;
            struct rect card = { frame * w, 0, (frame + 1) * w, h };
            pic = picture_at(list, 0);
            DRAW_FADED(dst, pic, x - w / 2, y - w / 2, alpha, &card, 0);

            if (t >= 0x100 && t < 0x140) {
                int grow = t * 2 - 0x100, fade = (0x140 - t) * 4;
                pic = picture_at(list, 2);
                PICTURE_SIZE(pic, &fw, &fh);
                int size[2] = { fw * grow / 256, fh * grow / 256 };
                pic = picture_at(list, 2);
                DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, fade, 0, size);
            }

            if (side != FIELD(int, self, 0x1c)) continue;

            if (base >= -0x140 && base < -0xc0) {
                int shine_w, shine_h, glint_w, glint_h;
                uint8_t *canvas = self + 0xb4;
                pic = picture_at(list, 3);
                PICTURE_SIZE(pic, &shine_w, &shine_h);
                pic = picture_at(list, 4);
                PICTURE_SIZE(pic, &glint_w, &glint_h);
                CALL(Surface_FillRect_4b1160, canvas, 0);
                pic = picture_at(list, 4);
                CALL(Surface_BlitConvert, canvas, pic, (shine_w + glint_w) * (base * 2 + 0x280) / 256 - glint_w, 0, 0, 0, 0);
                pic = picture_at(list, 3);
                CALL_THIS(VIRTUAL(canvas, 0x94), canvas, pic, 0, 0xff, 0, 0xff, 0);
                CALL_THIS(VIRTUAL(dst, 0xa0), dst, canvas, x - shine_w / 2, y - shine_w / 2, 0, 0, 0);
            }

            for (int n = 0; n < 5; n++) {
                static const int twinkle[8] = { 3, 2, 1, 0, 0, 1, 2, 3 };
                int age = base + 0x100 - n * 0x10, sw, sh;
                if (age < 0 || age >= 0x40) continue;
                pic = picture_at(list, 5);
                PICTURE_SIZE(pic, &sw, &sh);
                sw /= FIELD(int, FIELD(uint32_t, self, 0x30), 0x2c);
                int col = twinkle[age / 8];
                struct rect part = { col * sw, 0, (col + 1) * sw, sh };
                pic = picture_at(list, 5);
                CALL_THIS(VIRTUAL(dst, 0x4c), dst, pic, n * w / 4 - sw / 2 - w / 2 + x,
                          (n * 3 + k * 2) % 8 * h / 8 - sh / 2 - h / 2 + y, &part, 0, 0);
            }
        }
    }
    guest_shift(4);
}
