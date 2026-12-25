#include "../decomp.h"

/* scalar deleting destructor: calls destructor and conditionally frees memory */
GAME_FN(0x4a6400, THISCALL, void *, ScalarDeletingDestructor_4a6400, (void *self, uint32_t flags)) {
    CALL(sub_4a6420, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
