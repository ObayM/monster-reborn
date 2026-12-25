#include "../decomp.h"

/* Draws the decimal digits (plus optional sign) of a number using a glyph-drawing virtual method. */
typedef struct {
    uint32_t v0; /* 0x00 */
    uint32_t v1; /* 0x04 */
    uint32_t v2; /* 0x08 */
    uint32_t v3; /* 0x0c */
} Quad_480500;
_Static_assert(offsetof(Quad_480500, v0) == 0 && offsetof(Quad_480500, v1) == 4 &&
               offsetof(Quad_480500, v2) == 8 && offsetof(Quad_480500, v3) == 12, "Quad_480500");

static void DrawGlyph_480500(uint32_t target, uint32_t field4, uint32_t x, uint32_t arg3,
                             uint32_t arg5, Quad_480500 *quad) {
    uint32_t vtbl = FIELD(uint32_t, target, 0);
    uint32_t fn = FIELD(uint32_t, vtbl, 0x80);
    CALL_THIS(fn, target, field4, x, arg3, arg5, 0, (uint32_t)(uintptr_t)quad, 0, 0);
}

GAME_FN(0x480500, THISCALL, int32_t, NumberFont_DrawFaded,
        (uint32_t self, uint32_t target, uint32_t x, uint32_t arg3, uint32_t value,
         uint32_t arg5, uint32_t arg6, uint32_t step)) {
    if ((int32_t)arg5 >= 0x100) {
        return (int32_t)CALL(NumberFont_Draw, self, target, x, arg3, value, arg6, step);
    }

    uint32_t p1 = FIELD(uint32_t, self, 4);
    Quad_480500 quad;
    quad.v0 = FIELD(uint32_t, p1, 0x18);
    quad.v1 = FIELD(uint32_t, p1, 0x1c);
    quad.v2 = FIELD(uint32_t, p1, 0x20);
    quad.v3 = FIELD(uint32_t, p1, 0x24);

    uint32_t unit = CALL(NumberFont_GetDigitWidth, self);
    if (step == 0) {
        step = unit;
    }

    int32_t v = (int32_t)value;
    int32_t sgn = v >> 31;
    int32_t rem = (v ^ sgn) - sgn;

    do {
        int32_t q = rem / 10;
        int32_t r = rem % 10;
        x = x - step;
        quad.v0 = (uint32_t)r * unit;
        quad.v2 = quad.v0 + unit;
        uint32_t field4 = FIELD(uint32_t, self, 4);
        DrawGlyph_480500(target, field4, x, arg3, arg5, &quad);
        rem = q;
    } while (rem != 0);

    if (FIELD(int32_t, self, 8) >= 12) {
        if (v < 0) {
            quad.v0 = 11u * unit;
            quad.v2 = 12u * unit;
            x = x - step;
            uint32_t field4 = FIELD(uint32_t, self, 4);
            DrawGlyph_480500(target, field4, x, arg3, arg5, &quad);
            return (int32_t)x;
        }
        if ((arg6 & 0xff) != 0) {
            quad.v0 = 10u * unit;
            quad.v2 = 11u * unit;
            x = x - step;
            uint32_t field4 = FIELD(uint32_t, self, 4);
            DrawGlyph_480500(target, field4, x, arg3, arg5, &quad);
        }
    }
    return (int32_t)x;
}
