#include "../types/card_pile.h"
#include "../pictures.h"

/* draws a card being summoned: the card until 0x80, then a flash that grows out of it, three rays and a ring around it */
GAME_FN(0x43dbe0, THISCALL, void, BanishEffect_Draw, (BanishEffect *self, uint32_t dst))
{
    Layout *list = &self->pictures;
    int time = self->time + 8, i, w, h, size[2];
    uint32_t spot = self->spot, pic;
    self->time = time;
    uint64_t at = CALL64(Place_GetScreenPos, spot & 1, spot >> 1 & 0x1f, spot >> 6 & 0xff);
    int x = (uint32_t)at, y = at >> 32, card_w = CardArt_MiniWidth, card_h = CardArt_MiniHeight;
    if (self->time < 0x80) {
        pic = CALL(ImageList_Get, PICTURES, self->picture);
        CALL(Sprite_DrawRotated, dst, pic, x - card_w / 2, y - card_h / 2, ((Duel_Seats ^ self->spot) & 1) * 180, 0x10000);
    }
    if (self->time > 0x80) {
        i = 2;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = self->time;
        int bright = EASE(time - 0x80), scale = time > 0x80 ? (bright >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = time / 8 % 6 + 2;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, bright >> 7, 0, size);
    }
    if (self->time <= 0x80) {
        i = 1;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        int alpha = EASE(self->time * 2 - 0x100) >> 8;
        size[0] = alpha * w >> 8;
        size[1] = h;
        for (int ray = -1; ray <= 1; ray++) {
            int middle = ray * (w + 1) + x;
            i = 1;
            pic = picture(list, &i);
            DRAW_FADED(dst, pic, middle - size[0] / 2, y - size[1] / 2, alpha, 0, size);
        }
    }
    if (self->time >= 0x60) {
        i = 0;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = self->time;
        int alpha = (time > 0x80 ? EASE(time - 0x80) : EASE(time * 4)) >> 8;
        int scale = time > 0x80 ? (EASE(time - 0x80) >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = 0;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, alpha, 0, size);
    }
    if (self->time >= 0x100) {
        CALL_THIS(VIRTUAL(PICTURES, 0xc), PICTURES, self->picture);
        self->active = 0;
    }
}
