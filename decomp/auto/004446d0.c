#include "../decomp.h"

/* calls a pattern routine according to a table entry selected by the second argument */
typedef struct Inner4446d0 Inner4446d0;
struct Inner4446d0 {
    uint8_t pad00[0x0c];
    int32_t v0c;        /* 0x0c */
    uint32_t pad10;     /* 0x10 */
    int32_t v14;        /* 0x14 */
    uint32_t pad18;     /* 0x18 */
    int32_t v1c;        /* 0x1c */
    uint32_t pad20[3];  /* 0x20 */
    int32_t v2c;        /* 0x2c */
};
_Static_assert(offsetof(Inner4446d0, v0c) == 0x0c &&
               offsetof(Inner4446d0, v14) == 0x14 &&
               offsetof(Inner4446d0, v1c) == 0x1c &&
               offsetof(Inner4446d0, v2c) == 0x2c, "Inner4446d0");

typedef struct Outer4446d0 Outer4446d0;
struct Outer4446d0 {
    uint32_t pad00[9];  /* 0x00 */
    Inner4446d0 *inner; /* 0x24 */
};
_Static_assert(offsetof(Outer4446d0, inner) == 0x24, "Outer4446d0");

GAME_FN(0x4446d0, THISCALL, uint32_t, Match_DrawResultMarks,
        (Outer4446d0 *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5))
{
    Inner4446d0 *in = self->inner;

    int32_t n1 = in->v1c;
    int32_t n2 = in->v2c;
    uint32_t i2 = (uint32_t)in->v0c;
    uint32_t i3 = (uint32_t)in->v14;

    int32_t q1 = n1 / 1000;
    int32_t rem1 = n1 % 1000;
    int32_t rem2 = n2 % 1000;
    int32_t q2 = -(n2 / 1000);

    uint8_t kind = *(const uint8_t *)(ADDR(Match_DuelResults) + a2);

    uint32_t q1a2 = (uint32_t)q1 * a2;
    uint32_t rem1a2 = (uint32_t)rem1 * a2;

    if (kind == 1 || kind == 2) {
        uint32_t x1 = i2 + rem1a2 + a3;
        uint32_t y1 = i3 + q1a2 + a4;
        uint32_t op1 = (kind == 1) ? 4u : 2u;

        (void)CALL(Match_DrawMark, self, a1, op1, x1, y1, a5);

        uint32_t x2 = rem1a2 + (uint32_t)q2 + i2 + a3;
        uint32_t y2 = q1a2 + (uint32_t)rem2 + i3 + a4;
        uint32_t op2 = (kind == 1) ? 1u : 3u;

        return CALL(Match_DrawMark, self, a1, op2, x2, y2, a5);
    }

    if (kind == 3) {
        uint32_t x3 = (uint32_t)(q2 / 2) + i2 + rem1a2 + a3;
        uint32_t y3 = (uint32_t)(rem2 / 2) + i3 + q1a2 + a4;

        return CALL(Match_DrawMark, self, a1, 5u, x3, y3, a5);
    }

    return (uint32_t)kind - 3u;
}
