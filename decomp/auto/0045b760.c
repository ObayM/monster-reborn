#include "../types/std.h"

/* destroys the vector of strings: every element, then the array and its allocator block */
static void DestroyStringVector(void *obj) {
    Vector *vec = (Vector *)obj;
    uint8_t *last = vec->last;
    for (uint8_t *element = vec->first; element != last; element += sizeof(String))
        CALL(String_Tidy, (String *)element, 1);
    CALL(Mem_Free, vec->first);
    vec->first = NULL;
    vec->last = NULL;
    vec->end = NULL;
    CALL(Mem_Free, vec);
}

/* shared-ref destructor: the last holder destroys a vector of strings */
GAME_FN(0x45b760, THISCALL, void, SharedRef_DestructStringList, (SharedRef *self)) {
    self->vtbl = ADDR(StringListRef_Vtable);
    SHARED_REF_LEAVE(self, DestroyStringVector(obj))
    self->vtbl = ADDR(BaseRef_Vtable);
}
