#include "../decomp.h"

/* destructor: restores vtable, unregisters this from the registry map and destroys its element vector */
GAME_FN(0x40fc20, THISCALL, void, ObjectList_Destruct, (uint32_t *self)) {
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
    *(uint32_t *)self = ADDR(ObjectList_Vtable);

    key = (uint32_t)self;
    upper = CALL(DwordMap_UpperBound, (uint32_t *)0x5f3328, &key);
    lower = CALL(DwordMap_LowerBound, (uint32_t *)0x5f3328, &key);
    iter = lower;
    while (iter != upper) {
        CALL(DwordMap_Next, &iter);
    }
    CALL(DwordMap_EraseRange, (uint32_t *)0x5f3328, &out, lower, upper);

    base = (self != 0) ? ((uint8_t *)self + 4) : (uint8_t *)0;
    end = (uint32_t *)*(uint32_t *)(base + 8);
    p = (uint32_t *)*(uint32_t *)(base + 4);
    while (p != end) {
        uint32_t vtbl = *p;
        CALL_THIS(*(uint32_t *)vtbl, p, 0);
        p = (uint32_t *)((uint8_t *)p + 0x10);
    }
    CALL(Mem_Free, *(uint32_t *)(base + 4));
    *(uint32_t *)(base + 4) = 0;
    *(uint32_t *)(base + 8) = 0;
    *(uint32_t *)(base + 0xc) = 0;
    (void)unused;
}
