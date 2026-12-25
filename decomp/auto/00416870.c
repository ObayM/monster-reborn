#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x416870, THISCALL, void *, DeletingDestructor_416870, (void *self, uint32_t flags)) {
    CALL(sub_416890, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
