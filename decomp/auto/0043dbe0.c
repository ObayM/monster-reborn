#include "../pictures.h"

/* draws a card being summoned: the card until 0x80, then a flash that grows out of it, three rays and a ring around it */
GAME_FN(0x43dbe0, THISCALL, void, BanishEffect_Draw, (uint8_t *self, uint32_t dst))
{
    uint8_t *list = self + 0x20;
    int time = FIELD(int, self, 0x10) + 8, i, w, h, size[2];
    uint32_t spot = FIELD(uint16_t, self, 0x18), pic;
    FIELD(int, self, 0x10) = time;
    uint64_t at = CALL64(Place_GetScreenPos, spot & 1, spot >> 1 & 0x1f, spot >> 6 & 0xff);
    int x = (uint32_t)at, y = at >> 32, card_w = GAME_VAR(int, ADDR(CardArt_MiniWidth)), card_h = GAME_VAR(int, ADDR(CardArt_MiniHeight));
    if (FIELD(int, self, 0x10) < 0x80) {
        pic = CALL(ImageList_Get, PICTURES, FIELD(uint32_t, self, 0x14));
        CALL(Sprite_DrawRotated, dst, pic, x - card_w / 2, y - card_h / 2, ((Duel_Seats ^ FIELD(uint16_t, self, 0x18)) & 1) * 180, 0x10000);
    }
    if (FIELD(int, self, 0x10) > 0x80) {
        i = 2;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = FIELD(int, self, 0x10);
        int bright = EASE(time - 0x80), scale = time > 0x80 ? (bright >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = time / 8 % 6 + 2;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, bright >> 7, 0, size);
    }
    if (FIELD(int, self, 0x10) <= 0x80) {
        i = 1;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        int alpha = EASE(FIELD(int, self, 0x10) * 2 - 0x100) >> 8;
        size[0] = alpha * w >> 8;
        size[1] = h;
        for (int ray = -1; ray <= 1; ray++) {
            int middle = ray * (w + 1) + x;
            i = 1;
            pic = picture(list, &i);
            DRAW_FADED(dst, pic, middle - size[0] / 2, y - size[1] / 2, alpha, 0, size);
        }
    }
    if (FIELD(int, self, 0x10) >= 0x60) {
        i = 0;
        PICTURE_SIZE(picture(list, &i), &w, &h);
        time = FIELD(int, self, 0x10);
        int alpha = (time > 0x80 ? EASE(time - 0x80) : EASE(time * 4)) >> 8, scale = time > 0x80 ? (EASE(time - 0x80) >> 9) + 0x80 : 0x100;
        size[0] = w * scale >> 8;
        size[1] = h * scale >> 8;
        i = 0;
        pic = picture(list, &i);
        DRAW_FADED(dst, pic, x - size[0] / 2, y - size[1] / 2, alpha, 0, size);
    }
    if (FIELD(int, self, 0x10) >= 0x100) {
        CALL_THIS(VIRTUAL(PICTURES, 0xc), PICTURES, FIELD(uint32_t, self, 0x14));
        self[4] = 0;
    }
}
