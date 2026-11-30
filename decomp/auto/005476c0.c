#include "../decomp.h"

/* initializes a 5-field range/buffer struct: start, cur=start, two params, and a zeroed field */
typedef struct Range_5476c0 Range_5476c0;
struct Range_5476c0 {
    uint32_t start;   /* 0x00 */
    uint32_t cur;     /* 0x04 */
    uint32_t a;       /* 0x08 */
    uint32_t b;       /* 0x0c */
    uint32_t c;       /* 0x10 */
};
_Static_assert(offsetof(Range_5476c0, start) == 0 && offsetof(Range_5476c0, cur) == 4 && offsetof(Range_5476c0, a) == 8 && offsetof(Range_5476c0, b) == 0xc && offsetof(Range_5476c0, c) == 0x10, "Range_5476c0");

GAME_FN(0x5476c0, THISCALL, void, Range_Init_5476c0, (Range_5476c0 *self, uint32_t p1, uint32_t p2, uint32_t p3)) {
    self->cur = p1;
    self->start = p1;
    self->a = p2;
    self->b = p3;
    self->c = 0;
}
