#include "../decomp.h"

/* fills a small iterator-like object from a counter and a pointer to the current position */
typedef struct Obj_4137c0 Obj_4137c0;
struct Obj_4137c0 {
    uint32_t field00; /* 0x00 */
    uint32_t field04; /* 0x04 */
    uint32_t field08; /* 0x08 */
    uint32_t field0c; /* 0x0c */
};
_Static_assert(offsetof(Obj_4137c0, field00) == 0 && offsetof(Obj_4137c0, field04) == 4 &&
               offsetof(Obj_4137c0, field08) == 8 && offsetof(Obj_4137c0, field0c) == 0xc, "Obj_4137c0");

GAME_FN(0x4137c0, THISCALL, Obj_4137c0 *, Deque_InitIterator, (Obj_4137c0 *self, uint32_t a, uint32_t *b)) {
    self->field00 = *b;
    uint32_t limit = *b + 0xff0;
    self->field0c = (uint32_t)b;
    self->field04 = limit;
    self->field08 = a;
    return self;
}
