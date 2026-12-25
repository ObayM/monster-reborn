#include "../types/phase_buttons.h"
#include "../pictures.h"

/* draws the names of the turn's six phases: they come in one after the other, then the one it is glows */
GAME_FN(0x481420, THISCALL, void, PhaseButtons_Draw, (PhaseButtons *self, uint32_t dst))
{
#define DRAW_GLOW(alpha) CALL_THIS(VIRTUAL(dst, 0x18), dst, pic, x, y, alpha, &lit, 0, 0)
    Layout *pictures = &self->pictures;
    int mine = self->player == (~Duel_Seats & 1), i = 0, time;
    uint32_t pic = picture(pictures, &i);
    int w = FIELD(int, pic, 0x20) / 2, h = FIELD(int, pic, 0x24) / 2;

    if (self->reveal < 0x200) {
        for (int k = 0; k < 6; k++) {
            int offset = FIELD(int, pictures->list.names, k * 8 + 4), x = offset / 1000, y = offset % 1000;
            struct rect part;
            time = self->reveal - k * 0x18 - 0x40;
            if (time < 0) {
                int top = mine ? 0 : h;
                part = (struct rect){ 0, top, w, top + h };
                i = k;
            } else {
                if (time > 0x40) time = 0x40;
                int left = (8 - time / 8) * w;
                part = (struct rect){ left, 0, left + w, h };
                i = k + (mine + 1) * 6;
            }
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &part, 0);
        }
        return;
    }

    int top = mine ? h : 0;
    struct rect dark = { 0, top, w, h + top }, lit = { w, top, w + w, h + top };
    for (int k = 0; k < 6; k++) {
        int offset = FIELD(int, pictures->list.names, k * 8 + 4), x = offset / 1000, y = offset % 1000;
        if (k == self->phase) {
            time = self->glow;
            if (time >= 0x80 && time < 0x100) {
                i = k;
                pic = picture(pictures, &i);
                DRAW_PART(dst, pic, x, y, &lit, 0);
                continue;
            }
            uint32_t alpha = 0;
            if (time >= 0x100) alpha = time < 0x300 ? __builtin_abs(EASE((time - 0x100) / 2) >> 9) + 0x7f : 0xff;
            i = k;
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &dark, 0);
            i = k;
            pic = picture(pictures, &i);
            if (time < 0x80) alpha = (uint8_t)(FIELD(uint8_t, self, 0x14c) << 1);
            DRAW_GLOW(alpha);
        } else if (k == self->clicked) {
            i = k;
            pic = picture(pictures, &i);
            DRAW_PICTURE(dst, pic, x, y, &dark);
            struct rect mark = { dark.left, dark.top + 3, dark.left + 0x1d, dark.top + 0x39 };
            i = k;
            pic = picture(pictures, &i);
            CALL_THIS(VIRTUAL(dst, 0xac), dst, pic, x + mark.left, y + mark.top, 0x40, &mark, 0, 0);
            self->clicked = -1;
        } else {
            i = k;
            pic = picture(pictures, &i);
            DRAW_PART(dst, pic, x, y, &dark, 0);
        }
    }
}
