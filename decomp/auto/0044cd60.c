#include "../decomp.h"

/* Destructor: forgets this object's map entries, then destroys and frees the marks */
GAME_FN(0x44cd60, THISCALL, void, PlaceMarks_Destruct, (uint32_t *self)) {
    uint32_t key;
    uint32_t entry;
    uint32_t erased;
    uint32_t upper;
    uint32_t lower;
    uint32_t marks;
    uint32_t ref;
    uint32_t end;

    *self = ADDR(ObjectList_Vtable);

    key = (uint32_t)self;
    upper = CALL(DwordMap_UpperBound, (void *)ADDR(ObjectList_Set), &key);
    lower = CALL(DwordMap_LowerBound, (void *)ADDR(ObjectList_Set), &key);
    entry = lower;
    while (entry != upper) {
        CALL(DwordMap_Next, &entry);
    }
    CALL(DwordMap_EraseRange, (void *)ADDR(ObjectList_Set), &erased, lower, upper);

    /* marks is the vector 4 bytes into the object */
    if (self == 0) {
        marks = 0;
    } else {
        marks = (uint32_t)self + 4;
    }
    end = *(uint32_t *)(marks + 8);
    ref = *(uint32_t *)(marks + 4);
    while (ref != end) {
        CALL_THIS(*(uint32_t *)(*(uint32_t *)ref), (void *)ref, 0);
        ref += 0x10;
    }
    CALL(Mem_Free, *(uint32_t *)(marks + 4));
    *(uint32_t *)(marks + 4) = 0;
    *(uint32_t *)(marks + 8) = 0;
    *(uint32_t *)(marks + 0xc) = 0;
}
