#include "../decomp.h"

/* calls a base initializer, optionally frees the object, and returns it */
GAME_FN(0x449570, THISCALL, void *, FieldView_Delete, (void *self, uint32_t flags)) {
    CALL(FieldView_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
