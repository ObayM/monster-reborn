#include "../decomp.h"

/* calls a base initializer, optionally frees the object, and returns it */
GAME_FN(0x449570, THISCALL, void *, Object_InitAndMaybeFree, (void *self, uint32_t flags)) {
    CALL(Object_Destructor, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
