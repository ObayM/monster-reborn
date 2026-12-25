/* Numbers drawn from digit pictures */
#include "../types/number_font.h"

GAME_EMPTY_INIT(0x4801b0, NumberFont_StaticInit)

/* asks the glyph strip how tall its digits are */
GAME_FN(0x4801e0, THISCALL, uint32_t, NumberFont_GetHeight, (NumberFont *self)) {
    int32_t size[2] = { 0, 0 };
    Surface *glyphs = self->glyphs;
    VCALL(glyphs, SURFACE_GET_SIZE, &size[1], &size[0]);
    return size[0];
}

/* asks the glyph strip for its size and divides the width by the column count */
GAME_FN(0x480200, THISCALL, int32_t, NumberFont_GetDigitWidth, (NumberFont *self)) {
    int32_t size[2] = { 0, 0 };
    Surface *glyphs = self->glyphs;
    VCALL(glyphs, SURFACE_GET_SIZE, &size[0], &size[1]);
    return size[0] / self->columns;
}

/* width of the decimal digits of a number, one digit wider when the caller asks for a sign and the font has one */
GAME_FN(0x480230, THISCALL, int32_t, NumberFont_MeasureWidth, (NumberFont *self, int32_t value, uint32_t with_sign, int32_t step))
{
    int32_t width = 0;
    if (step == 0) {
        step = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    }
    do {
        width += step;
        value /= 10;
    } while (value != 0);
    if (self->columns >= 12 && (uint8_t)with_sign != 0) {
        width += step;
    }
    return width;
}

/* draws one digit of the strip onto a surface, right aligned inside the given width */
GAME_FN(0x480280, THISCALL, uint32_t, NumberFont_DrawDigit,
        (NumberFont *self, Surface *target, uint32_t x, uint32_t y, uint32_t digit, uint32_t width))
{
    Surface *glyphs = self->glyphs;
    uint32_t rect[4] = { glyphs->clip_left, glyphs->clip_top, glyphs->clip_right, glyphs->clip_bottom };

    uint32_t glyph_width = CALL(NumberFont_GetDigitWidth, self);
    uint32_t used = width ? width : glyph_width;
    uint32_t left = x - used;

    uint32_t cell = glyph_width * digit;
    rect[0] = cell;
    rect[2] = cell + glyph_width;

    glyphs = self->glyphs;
    VCALL(target, SURFACE_COPY_KEYED, glyphs, left, y, rect, 0, 0);
    return left;
}

/* like NumberFont_DrawDigit, but blends the digit with a fade level below 0x100 */
GAME_FN(0x480300, THISCALL, int32_t, NumberFont_DrawDigitFaded,
        (NumberFont *self, Surface *target, uint32_t x, uint32_t y, uint32_t digit, uint32_t fade, uint32_t width))
{
    if ((int32_t)fade >= 0x100) {
        return (int32_t)CALL(NumberFont_DrawDigit, self, target, x, y, digit, width);
    }

    Surface *glyphs = self->glyphs;
    uint32_t rect[4] = { glyphs->clip_left, glyphs->clip_top, glyphs->clip_right, glyphs->clip_bottom };

    uint32_t glyph_width = CALL(NumberFont_GetDigitWidth, self);
    uint32_t used = width ? width : glyph_width;
    uint32_t left = x - used;

    uint32_t cell = glyph_width * digit;
    rect[0] = cell;
    rect[2] = cell + glyph_width;

    glyphs = self->glyphs;
    VCALL(target, SURFACE_MIX2_KEYED, glyphs, left, y, fade, 0, rect, 0, 0);
    return (int32_t)left;
}

/* draws a number right to left with the font's digit glyphs, then a minus or plus sign if the font has 12 columns */
GAME_FN(0x4803c0, THISCALL, int32_t, NumberFont_Draw, (NumberFont *self, uint32_t *target, int32_t x, int32_t y, int32_t value, uint32_t plus, int32_t step)) {
    Surface *glyphs = self->glyphs;
    int32_t rect[4];
    rect[0] = glyphs->clip_left;
    rect[1] = glyphs->clip_top;
    rect[2] = glyphs->clip_right;
    rect[3] = glyphs->clip_bottom;
    int32_t width = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    if (step == 0) step = width;
    int32_t remaining = (value ^ (value >> 31)) - (value >> 31);
    do {
        x -= step;
        rect[0] = (remaining % 10) * width;
        rect[2] = rect[0] + width;
        VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
        remaining /= 10;
    } while (remaining != 0);
    if (self->columns >= 12) {
        if (value < 0) {
            rect[0] = width * 11;
            rect[2] = width * 12;
            x -= step;
            VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
            return x;
        }
        if ((plus & 0xff) != 0) {
            rect[0] = width * 10;
            rect[2] = width * 11;
            x -= step;
            VCALL(target, 0x08, self->glyphs, x, y, rect, 0, 0);
        }
    }
    return x;
}

/* the same drawing as NumberFont_Draw, but through the target's faded draw at vtable 0x80 while fade is below 0x100 */
static void DrawFadedGlyph(uint32_t target, Surface *glyphs, uint32_t x, uint32_t y, int32_t fade, int32_t *rect) {
    VCALL(target, 0x80, glyphs, x, y, fade, 0, rect, 0, 0);
}

GAME_FN(0x480500, THISCALL, int32_t, NumberFont_DrawFaded,
        (NumberFont *self, uint32_t target, uint32_t x, uint32_t y, int32_t value, int32_t fade, uint32_t plus, uint32_t step)) {
    if (fade >= 0x100) {
        return (int32_t)CALL(NumberFont_Draw, self, target, x, y, value, plus, step);
    }

    Surface *glyphs = self->glyphs;
    int32_t rect[4];
    rect[0] = glyphs->clip_left;
    rect[1] = glyphs->clip_top;
    rect[2] = glyphs->clip_right;
    rect[3] = glyphs->clip_bottom;
    int32_t width = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    if (step == 0) step = width;
    int32_t remaining = (value ^ (value >> 31)) - (value >> 31);
    do {
        int32_t quotient = remaining / 10;
        x -= step;
        rect[0] = (remaining % 10) * width;
        rect[2] = rect[0] + width;
        DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
        remaining = quotient;
    } while (remaining != 0);

    if (self->columns >= 12) {
        if (value < 0) {
            rect[0] = width * 11;
            rect[2] = width * 12;
            x -= step;
            DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
            return (int32_t)x;
        }
        if ((plus & 0xff) != 0) {
            rect[0] = width * 10;
            rect[2] = width * 11;
            x -= step;
            DrawFadedGlyph(target, self->glyphs, x, y, fade, rect);
        }
    }
    return (int32_t)x;
}

/* draws a value centred on the given position */
GAME_FN(0x480690, THISCALL, uint32_t, NumberFont_DrawCentered, (NumberFont *self, uint32_t target, int32_t x, int32_t y, uint32_t value, uint32_t plus, uint32_t step)) {
    int32_t center_x = x + (int32_t)CALL(NumberFont_MeasureWidth, self, value, plus, step) / 2;
    int32_t center_y = y - (int32_t)CALL(NumberFont_GetHeight, self) / 2;
    return CALL_FAST(AT_NumberFont_Draw, self, (uint32_t)center_x, target, (uint32_t)center_x, (uint32_t)center_y, value, plus, step);
}

/* draws a number as digit sprites, right to left, rising in a vertical arc while anim runs down from 0xff */
GAME_FN(0x4806f0, THISCALL, int32_t, NumberFont_DrawBouncing, (void *self, uint32_t *target, int32_t x, int32_t y, int32_t num, int32_t anim, uint32_t plus, int32_t step_x)) {
    int32_t digits[12];
    int32_t rect[4];
    int32_t count, value, width, height, angle_step, i, angle, steep_angle;
    int32_t *digit;
    uint32_t sign;
    uint32_t glyph;

    if (anim < 1) {
        return x;
    }
    if (anim >= 0x100) {
        return (int32_t)CALL_FAST(AT_NumberFont_Draw, self, target, target, x, y, num, plus, step_x);
    }

    sign = (uint32_t)(num >> 31);
    value = (int32_t)(((uint32_t)num ^ sign) - sign);
    count = 0;
    do {
        digits[count++] = value % 10;
        value /= 10;
    } while (value != 0);

    /* the 12 glyph font also has a minus and a plus after the digits */
    if (FIELD(int32_t, self, 8) >= 0xc) {
        if (num < 0) {
            digits[count++] = 11;
        } else if ((uint8_t)plus != 0) {
            digits[count++] = 10;
        }
    }

    width = (int32_t)CALL(NumberFont_GetDigitWidth, self);
    height = (int32_t)CALL(NumberFont_GetHeight, self);
    if (step_x == 0) {
        step_x = width;
    }

    glyph = FIELD(uint32_t, self, 4) + 0x18;
    rect[0] = FIELD(int32_t, glyph, 0);
    rect[1] = FIELD(int32_t, glyph, 4);
    rect[2] = FIELD(int32_t, glyph, 8);
    rect[3] = FIELD(int32_t, glyph, 0xc);

    if (count > 1) {
        angle_step = 0x40 / (count - 1);
    } else {
        angle_step = 0;
    }
    if (count <= 0) {
        return x;
    }

    digit = digits;
    angle = anim * 2 - 0x80;
    steep_angle = anim * 4 - 0x80;
    i = count;
    for (;;) {
        int32_t yy;
        x -= step_x;
        rect[0] = *digit * width;
        rect[2] = rect[0] + width;
        if (anim >= 0) {
            uint32_t draw_fn = ((uint32_t *)*target)[2];
            if (anim < 0x80) {
                int32_t rise = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(angle & 0x1ff) * 4);
                yy = y - ((rise * height) >> 16);
            } else if (anim < 0xc0) {
                int32_t rise = GAME_VAR(int32_t, ADDR(Math_Cosines) + (uint32_t)(steep_angle & 0x1ff) * 4);
                int32_t quarter = (height + ((height >> 31) & 3)) >> 2;
                yy = y - ((rise * quarter) >> 16);
            } else {
                yy = y;
            }
            CALL_THIS(draw_fn, target, FIELD(uint32_t, self, 4), x, yy, rect, 0, 0);
        }
        angle -= angle_step * 2;
        steep_angle -= angle_step * 4;
        anim -= angle_step;
        digit++;
        i--;
        if (i == 0) {
            break;
        }
    }
    return x;
}
