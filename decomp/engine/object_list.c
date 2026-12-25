/* Registry of on-screen objects */
#include "../types/std.h"

/* constructor: zeroes the item vector, sets the vtable and registers this in the global registry map */
GAME_FN(0x40fbb0, THISCALL, uint32_t *, ObjectList_Construct, (uint32_t *self))
{
    uint32_t out[2];
    uint32_t key[2] = { (uint32_t)self, (uint32_t)self };
    Vector *items = (Vector *)((uint8_t *)self + 4);

    items->alloc = 0;
    items->first = NULL;
    items->last = NULL;
    items->end = NULL;
    *self = ADDR(ObjectList_Vtable);
    CALL(DwordMap_InsertUnique, ADDR(ObjectList_Set), out, key);
    return self;
}

/* destructor: restores the vtable, removes this from the registry map and destroys its element vector */
GAME_FN(0x40fc20, THISCALL, void, ObjectList_Destruct, (uint32_t *self))
{
    uint32_t unused = (uint32_t)self;
    *(uint32_t *)self = ADDR(ObjectList_Vtable);

    uint32_t key = (uint32_t)self;
    uint32_t upper = CALL(DwordMap_UpperBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    uint32_t lower = CALL(DwordMap_LowerBound, (uint32_t *)ADDR(ObjectList_Set), &key);
    uint32_t iter = lower;
    while (iter != upper) {
        CALL(DwordMap_Next, &iter);
    }
    uint32_t out;
    CALL(DwordMap_EraseRange, (uint32_t *)ADDR(ObjectList_Set), &out, lower, upper);

    uint8_t *base = (self != 0) ? (uint8_t *)self + 4 : (uint8_t *)0;
    uint32_t *end = (uint32_t *)*(uint32_t *)(base + 8);
    uint32_t *item = (uint32_t *)*(uint32_t *)(base + 4);
    while (item != end) {
        CALL_THIS(*(uint32_t *)*item, item, 0);
        item = (uint32_t *)((uint8_t *)item + 0x10);
    }
    CALL(Mem_Free, *(uint32_t *)(base + 4));
    *(uint32_t *)(base + 4) = 0;
    *(uint32_t *)(base + 8) = 0;
    *(uint32_t *)(base + 0xc) = 0;
    (void)unused;
}

GAME_DELETE(0x40fcf0, ObjectList_Delete, ObjectList_Destruct)
