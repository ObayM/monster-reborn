#include "../decomp.h"

/* draws the win/draw marks of the finished duels of a match, according to Match_DuelResults */
typedef struct Inner4446d0 Inner4446d0;
struct Inner4446d0 {
    uint8_t pad00[0x0c];
    int32_t x_base;     /* 0x0c */
    uint32_t pad10;     /* 0x10 */
    int32_t y_base;     /* 0x14 */
    uint32_t pad18;     /* 0x18 */
    int32_t step;       /* 0x1c */
    uint32_t pad20[3];  /* 0x20 */
    int32_t step2;      /* 0x2c */
};
_Static_assert(offsetof(Inner4446d0, x_base) == 0x0c &&
               offsetof(Inner4446d0, y_base) == 0x14 &&
               offsetof(Inner4446d0, step) == 0x1c &&
               offsetof(Inner4446d0, step2) == 0x2c, "Inner4446d0");

typedef struct Outer4446d0 Outer4446d0;
struct Outer4446d0 {
    uint32_t pad00[9];  /* 0x00 */
    Inner4446d0 *inner; /* 0x24 */
};
_Static_assert(offsetof(Outer4446d0, inner) == 0x24, "Outer4446d0");

GAME_FN(0x4446d0, THISCALL, uint32_t, Match_DrawResultMarks,
        (Outer4446d0 *self, uint32_t draw, uint32_t result, uint32_t base_x, uint32_t base_y, uint32_t extra))
{
    Inner4446d0 *in = self->inner;

    uint8_t kind = *(const uint8_t *)(ADDR(Match_DuelResults) + result);

    uint32_t x_off = (uint32_t)in->x_base;
    uint32_t y_off = (uint32_t)in->y_base;

    int32_t step = in->step;
    int32_t step2 = in->step2;
    int32_t step_y = step / 1000;
    int32_t step_x = step % 1000;
    int32_t step2_y = step2 % 1000;
    int32_t step2_x = -(step2 / 1000);

    uint32_t step_x_all = (uint32_t)step_x * result;
    uint32_t step_y_all = (uint32_t)step_y * result;

    if (kind == 1 || kind == 2) {
        uint32_t x = x_off + step_x_all + base_x;
        uint32_t y = y_off + step_y_all + base_y;

        CALL(Match_DrawMark, self, draw, (kind == 1) ? 4u : 2u, x, y, extra);

        x = step_x_all + (uint32_t)step2_x + x_off + base_x;
        y = step_y_all + (uint32_t)step2_y + y_off + base_y;

        return CALL(Match_DrawMark, self, draw, (kind == 1) ? 1u : 3u, x, y, extra);
    }

    if (kind == 3) {
        uint32_t x = (uint32_t)(step2_x / 2) + x_off + step_x_all + base_x;
        uint32_t y = (uint32_t)(step2_y / 2) + y_off + step_y_all + base_y;

        return CALL(Match_DrawMark, self, draw, 5u, x, y, extra);
    }

    return (uint32_t)kind - 3u;
}
