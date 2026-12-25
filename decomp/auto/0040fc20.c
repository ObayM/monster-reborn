#include "../decomp.h"

/* destructor: restores vtable, unregisters this from the registry map and destroys its element vector */
GAME_FN(0x40fc20, THISCALL, void, Obj_Dtor_40fc20, (uint32_t *self)) {
    uint32_t key;
    uint32_t iter;
    uint32_t out;
    uint32_t upper;
    uint32_t lower;
    uint8_t *base;
    uint32_t *p;
    uint32_t *end;
    uint32_t unused;

    unused = (uint32_t)self;
    *(uint32_t *)self = 0x5da604;

    key = (uint32_t)self;
    upper = CALL(Map_UpperBound_413840, (uint32_t *)0x5f3328, &key);
    lower = CALL(Map_LowerBound_4137f0, (uint32_t *)0x5f3328, &key);
    iter = lower;
    while (iter != upper) {
        CALL(TreeIter_Next_412a60, &iter);
    }
    CALL(Tree_EraseRange_412cd0, (uint32_t *)0x5f3328, &out, lower, upper);

    base = (self != 0) ? ((uint8_t *)self + 4) : (uint8_t *)0;
    end = (uint32_t *)*(uint32_t *)(base + 8);
    p = (uint32_t *)*(uint32_t *)(base + 4);
    while (p != end) {
        uint32_t vtbl = *p;
        CALL_THIS(*(uint32_t *)vtbl, p, 0);
        p = (uint32_t *)((uint8_t *)p + 0x10);
    }
    CALL(sub_54a2d0, *(uint32_t *)(base + 4));
    *(uint32_t *)(base + 4) = 0;
    *(uint32_t *)(base + 8) = 0;
    *(uint32_t *)(base + 0xc) = 0;
    (void)unused;
}
