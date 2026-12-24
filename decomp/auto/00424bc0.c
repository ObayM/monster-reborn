#include "../decomp.h"

typedef struct Rect4 {
    uint32_t left;   /* 0x00 */
    uint32_t top;    /* 0x04 */
    uint32_t right;  /* 0x08 */
    uint32_t bottom; /* 0x0c */
} Rect4;
_Static_assert(offsetof(Rect4, left) == 0 && offsetof(Rect4, top) == 4 &&
               offsetof(Rect4, right) == 8 && offsetof(Rect4, bottom) == 0xc, "Rect4");

static uint32_t Div256Trunc_424bc0(uint32_t x) {
    if (x & 0x80000000u) x += 0xffu;
    return (x >> 8) | ((x & 0x80000000u) ? 0xff000000u : 0u);
}

static uint32_t Div2Trunc_424bc0(uint32_t x) {
    if (x & 0x80000000u) x += 1u;
    return (x >> 1) | ((x & 0x80000000u) ? 0x80000000u : 0u);
}

/* Scales coordinates around (400,300) and calls the object's vtable slot 3 with a rectangle */
GAME_FN(0x424bc0, CDECLCALL, uint32_t, ScaleRectAndCall_424bc0,
        (uint32_t *self, uint32_t a2, int32_t a3, int32_t a4,
         int32_t a5, int32_t a6, int32_t a7)) {
    uint32_t n1 = (((uint32_t)a3 - 400u) * (uint32_t)a7) + 0x19000u;
    uint32_t n2 = (((uint32_t)a4 - 300u) * (uint32_t)a7) + 0x12c00u;

    uint32_t p5v = ((uint32_t)a5 - 400u) * (uint32_t)a7;
    uint32_t n3 = p5v + p5v + 0x32000u;

    uint32_t p6v = ((uint32_t)a6 - 300u) * (uint32_t)a7;
    uint32_t n4 = p6v + p6v + 0x25800u;

    uint32_t q1 = Div256Trunc_424bc0(n1);
    uint32_t q2 = Div256Trunc_424bc0(n2);
    uint32_t h3 = Div2Trunc_424bc0(Div256Trunc_424bc0(n3));
    uint32_t h4 = Div2Trunc_424bc0(Div256Trunc_424bc0(n4));

    Rect4 rect;
    rect.left = q1 - h3;
    rect.top = q2 - h4;
    rect.bottom = q2 + h4;

    uint32_t vtable = *self;
    rect.right = q1 + h3;
    uint32_t fn = ((uint32_t *)vtable)[3];

    CALL_THIS(fn, self, a2, 0, 0, 0, 0, &rect);
    return 0;
}
