#include "../decomp.h"

/* destructor body: takes this screen's list object out of the global screen map, destroys the
 * 16-byte entries of its embedded vector, frees the vector and resets the base vtable */
GAME_FN(0x485200, THISCALL, uint32_t, BustUpScreen_Destruct, (uint32_t *self)) {
    struct {                /* the original's frame block, kept as one struct so the layout stays */
        uint32_t key;
        int32_t count;
        uint32_t saved_self;
        uint32_t saved_list;
        uint32_t upper_it;
        uint32_t lower_it;
        uint32_t erase_it;
    } f;
    uint32_t *list = self + 4;
    uint32_t *upper, *lower;
    uint32_t first, last;
    uint32_t *vector;
    uint32_t *element, *end;
    uint32_t freed;

    f.saved_self = (uint32_t)self;
    f.saved_list = (uint32_t)list;
    list[0] = ADDR(ObjectList_Vtable);
    f.key = (uint32_t)list;
    upper = (uint32_t *)CALL(DwordMap_FindUpper, ADDR(ObjectList_Set), &f.upper_it, (uint32_t)&f.key);
    lower = (uint32_t *)CALL(DwordMap_FindLower, ADDR(ObjectList_Set), &f.lower_it, (uint32_t)&f.key);
    last = *upper;
    first = *lower;
    f.count = 0;
    CALL(DwordMap_Distance, first, last, &f.count, f.lower_it);
    CALL(DwordMap_EraseRange, ADDR(ObjectList_Set), &f.erase_it, first, last);
    if (list == 0) {
        vector = 0;
    } else {
        vector = list + 1;
    }
    end = (uint32_t *)vector[2];
    for (element = (uint32_t *)vector[1]; element != end; element += 4) {
        CALL_THIS(*(uint32_t *)*element, element, 0);
    }
    freed = CALL(Mem_Free, vector[1]);
    vector[1] = 0;
    vector[2] = 0;
    vector[3] = 0;
    *(uint32_t *)f.saved_self = ADDR(Screen_BaseVtable);
    return freed;
}
