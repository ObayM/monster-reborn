#include "../decomp.h"

/* calls base initializer, optionally frees/destroys the enclosing object, returns pointer to it */
GAME_FN(0x493830, THISCALL, uint32_t, sub_493830, (uint32_t *self, uint32_t flags)) {
    CALL(sub_493860, self);
    if ((flags & 1) != 0) {
        CALL(sub_54a2d0, (uint32_t)(self - 1));
    }
    return (uint32_t)(self - 1);
}
