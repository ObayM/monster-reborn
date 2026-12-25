#include "../decomp.h"

/* copy constructor for a vector of 16-byte elements (byte header at +0, begin/end/cap at +4/+8/+0xc) */
typedef struct Vec16 Vec16;
struct Vec16 {
    uint8_t head;   /* 0x00 */
    uint8_t *first; /* 0x04 */
    uint8_t *last;  /* 0x08 */
    uint8_t *end;   /* 0x0c */
};
_Static_assert(offsetof(Vec16, first) == 4 && offsetof(Vec16, last) == 8 && offsetof(Vec16, end) == 0xc, "Vec16");

GAME_FN(0x477960, THISCALL, Vec16 *, Vector_ConstructTileCopy, (Vec16 *self, Vec16 *src)) {
    int32_t n;
    uint8_t *dst;
    uint8_t *p;
    uint8_t *e;
    self->head = src->head;
    if (src->first == NULL) {
        n = 0;
    } else {
        n = (int32_t)(src->last - src->first) >> 4;
    }
    if (n < 0) {
        n = 0;
    }
    dst = (uint8_t *)CALL(Mem_Alloc, (uint32_t)(n << 4));
    self->first = dst;
    e = src->last;
    p = src->first;
    for (; p != e; p += 0x10) {
        CALL(SharedRef_CopyTile, (uint32_t)dst, (uint32_t)p);
        dst += 0x10;
    }
    self->last = dst;
    self->end = dst;
    return self;
}
