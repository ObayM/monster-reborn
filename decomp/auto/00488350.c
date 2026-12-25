#include "../pictures.h"

/* draws a wheel's window (the first picture, turned by its position) and the frame below it */
GAME_FN(0x488350, THISCALL, uint32_t, Dialog_DrawWindow, (uint8_t *self, uint32_t dst, uint32_t unused, int y, uint8_t *offset))
{
    if (offset) y += FIELD(int, offset, 4);
    int size = FIELD(int, self, 0x30), i = 0, w, h;
    y -= size / 2;
    int bottom = size + y;
    uint8_t *list = self + 0x5c;
    PICTURE_SIZE(picture(list, &i), &w, &h);
    int x = FIELD(int, self, 0x1c) - w / 2, turned = FIELD(int, FIELD(uint32_t, self, 0x64), 4) % 1000;
    struct rect part = { 0, 0, w, FIELD(int, self, 0x30) + turned };
    i = 0;
    uint32_t pic = picture(list, &i);
    DRAW_PICTURE(dst, pic, x, y - turned, &part);
    i = 1;
    int up = FIELD(int, FIELD(uint32_t, self, 0x64), 0xc);
    pic = picture(list, &i);
    return DRAW_PICTURE(dst, pic, x, bottom - up, 0);
}
