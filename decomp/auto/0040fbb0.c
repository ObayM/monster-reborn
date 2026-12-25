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
