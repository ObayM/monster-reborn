#include "../decomp.h"

/* scalar deleting destructor */
GAME_FN(0x416870, THISCALL, void *, DeletingDestructor_416870, (void *self, uint32_t flags)) {
    CALL_THIS(0x416890, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
