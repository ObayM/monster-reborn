#include "../types/place_marks.h"

/* Destructor: forgets this object's map entries, then destroys and frees the marks */
GAME_FN(0x44cd60, THISCALL, void, PlaceMarks_Destruct, (PlaceMarks *self)) {
    uint32_t key;
    uint32_t erased;
    uint32_t *upper;
    uint32_t *lower;
    uint32_t *entry;
    Vector *marks;
    SharedRef *ref;
    SharedRef *last;

    self->vtbl = ADDR(ObjectList_Vtable);

    key = (uint32_t)self;
    upper = (uint32_t *)CALL(DwordMap_UpperBound, &ObjectList_Set, &key);
    lower = (uint32_t *)CALL(DwordMap_LowerBound, &ObjectList_Set, &key);
    entry = lower;
    while (entry != upper) {
        CALL(DwordMap_Next, &entry);
    }
    CALL(DwordMap_EraseRange, &ObjectList_Set, &erased, lower, upper);

    marks = self ? &self->marks : NULL;
    last = (SharedRef *)marks->last;
    ref = (SharedRef *)marks->first;
    while (ref != last) {
        VCALL(ref, 0, 0);
        ref++;
    }
    CALL(Mem_Free, marks->first);
    marks->first = NULL;
    marks->last = NULL;
    marks->end = NULL;
}
