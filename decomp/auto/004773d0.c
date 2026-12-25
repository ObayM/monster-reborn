#include <math.h>
#include "../pictures.h"

/* draws a line of dashes that run along it: the list's first picture stretched across, its second one down, or the first turned */
GAME_FN(0x4773d0, THISCALL, uint32_t, DashRect_DrawSide, (uint8_t *self, uint32_t dst, int x1, int y1, int x2, int y2, uint32_t unused))
{
    uint8_t *list = self + 0x14;
    int shift = 7 - ((int)(FIELD(uint32_t, self, 0x130) << 3) / 64 & 7), i = 0, w, h;
    PICTURE_SIZE(picture(list, &i), &w, &h);
    if (y1 == y2) {
        struct rect part = { shift, 0, __builtin_abs(x2 - x1) + shift, h };
        i = 0;
        uint32_t pic = picture(list, &i);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }
    if (x1 == x2) {
        struct rect part = { 0, shift, h, __builtin_abs(y2 - y1) + shift };
        i = 1;
        uint32_t pic = picture(list, &i);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }
    int dx = x2 - x1, dy = y2 - y1;
    struct rect part = { shift, 0, (int)(int64_t)(sqrtl(dy * dy + dx * dx) + shift), h };
    int angle = (int)(int64_t)(atan2l(dy, dx) * GAME_VAR(double, 0x5da730) / GAME_VAR(double, 0x5db640));
    i = 0;
    uint32_t pic = picture(list, &i);
    return CALL(Sprite_DrawRotatedScaled, dst, pic, x1, y1, angle, 0x10000, 0, &part, 0);
}
