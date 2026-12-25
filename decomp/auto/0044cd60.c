#include "../decomp.h"

/* Destructor: resets vtable, removes map entries keyed by this, destroys container elements and frees storage */
GAME_FN(0x44cd60, THISCALL, void, PlaceMarks_Destruct, (uint32_t *self)) {
    uint32_t key;
    uint32_t it;
    uint32_t out;
    uint32_t upper;
    uint32_t lower;
    uint32_t base;
    uint32_t elem;
    uint32_t end;

    *self = ADDR(ObjectList_Vtable);

    key = (uint32_t)self;
    upper = CALL(DwordMap_UpperBound, (void *)0x5f3328, &key);
    lower = CALL(DwordMap_LowerBound, (void *)0x5f3328, &key);
    it = lower;
    while (it != upper) {
        CALL(DwordMap_Next, &it);
    }
    CALL(DwordMap_EraseRange, (void *)0x5f3328, &out, lower, upper);

    if (self == 0) {
        base = 0;
    } else {
        base = (uint32_t)self + 4;
    }
    end = *(uint32_t *)(base + 8);
    elem = *(uint32_t *)(base + 4);
    while (elem != end) {
        uint32_t fn = *(uint32_t *)(*(uint32_t *)elem);
        CALL_THIS(fn, (void *)elem, 0);
        elem += 0x10;
    }
    CALL(Mem_Free, *(uint32_t *)(base + 4));
    *(uint32_t *)(base + 4) = 0;
    *(uint32_t *)(base + 8) = 0;
    *(uint32_t *)(base + 0xc) = 0;
}
