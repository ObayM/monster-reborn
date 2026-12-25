#include "../decomp.h"

/* sets vtable and optionally frees the object */
GAME_FN(0x492640, THISCALL, uint32_t *, sub_492640, (uint32_t *self, uint32_t flags)) {
    *(uint32_t *)self = STR(0x5dc034, "$<\\");
    if (flags & 1) {
        CALL(sub_54a2d0, (uint32_t)self);
    }
    return self;
}
