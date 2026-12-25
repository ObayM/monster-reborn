#include "../types/dash_rect.h"
#include "../pictures.h"

/* draws a line of dashes that run along it: the list's first picture stretched across, its second one down, or the first turned */
GAME_FN(0x4773d0, THISCALL, uint32_t, DashRect_DrawSide, (DashRect *self, uint32_t dst, int x1, int y1, int x2, int y2, uint32_t unused))
{
    Layout *list = &self->pictures;
    int shift = 7 - ((self->phase << 3) / 64 & 7);
    int width, height;
    int index = 0;
    PICTURE_SIZE(picture(list, &index), &width, &height);
    struct rect part;
    uint32_t pic;

    if (y1 == y2) {
        part.left = shift;
        part.top = 0;
        part.right = __builtin_abs(x2 - x1) + shift;
        part.bottom = height;
        index = 0;
        pic = picture(list, &index);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }
    if (x1 == x2) {
        part.left = 0;
        part.top = shift;
        part.right = height;
        part.bottom = __builtin_abs(y2 - y1) + shift;
        index = 1;
        pic = picture(list, &index);
        return DRAW_PART(dst, pic, x1, y1, &part, 0);
    }

    int dx = x2 - x1, dy = y2 - y1;
    part.left = shift;
    part.top = 0;
    part.right = (int)(int64_t)(sqrtl(dy * dy + dx * dx) + shift);
    part.bottom = height;
    int angle = (int)(int64_t)(atan2l(dy, dx) * GAME_VAR(double, 0x5da730) / GAME_VAR(double, 0x5db640));
    index = 0;
    pic = picture(list, &index);
    return CALL(Sprite_DrawRotatedScaled, dst, pic, x1, y1, angle, 0x10000, 0, &part, 0);
}
