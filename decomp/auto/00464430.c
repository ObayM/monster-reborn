#include "../decomp.h"

/* the deleting destructor thunk: destructs, then frees the object when asked */
GAME_FN(0x464430, THISCALL, uint32_t, NewBadge_Delete, (uint32_t self, uint32_t flags)) {
    CALL(NewBadge_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return self;
}
