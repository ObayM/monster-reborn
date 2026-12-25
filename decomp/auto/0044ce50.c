#include "../decomp.h"

typedef struct Vec44ce50 {
    uint32_t unknown0; /* 0x00 */
    uint32_t begin;    /* 0x04 */
    uint32_t end;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
} Vec44ce50;
_Static_assert(offsetof(Vec44ce50, begin) == 0x04 &&
               offsetof(Vec44ce50, end) == 0x08 &&
               offsetof(Vec44ce50, cap) == 0x0c, "Vec44ce50");

/* destructor that unregisters its key range and destroys/frees its vector elements */
GAME_FN(0x44ce50, THISCALL, uint32_t, Obj_Destructor_44ce50, (uint32_t *self)) {
    uint32_t key;
    uint32_t upper, lower, iter, out;
    Vec44ce50 *vec;
    uint32_t end, cursor, begin, ret;

    self[0] = 0x5da604;

    key = (uint32_t)(uintptr_t)self;
    upper = CALL(Map_UpperBound_413840, (uint32_t *)0x5f3328, &key);
    lower = CALL(Map_LowerBound_4137f0, (uint32_t *)0x5f3328, &key);

    iter = lower;
    while (iter != upper) {
        CALL(TreeIter_Next_412a60, &iter);
    }

    CALL(Tree_EraseRange_412cd0, (uint32_t *)0x5f3328, &out, lower, upper);

    vec = self ? (Vec44ce50 *)((char *)self + 4) : (Vec44ce50 *)0;
    end = vec->end;
    cursor = vec->begin;
    while (cursor != end) {
        uint32_t vtbl = FIELD(uint32_t, (void *)cursor, 0);
        CALL_THIS(FIELD(uint32_t, (void *)vtbl, 0), (void *)cursor, 0);
        cursor += 0x10;
    }

    begin = vec->begin;
    ret = CALL(sub_54a2d0, begin);
    vec->begin = 0;
    vec->end = 0;
    vec->cap = 0;
    return ret;
}
