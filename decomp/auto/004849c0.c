#include "../decomp.h"

/* scalar deleting destructor: calls destructor, then frees memory if flags & 1 */
GAME_FN(0x4849c0, THISCALL, void *, ScalarDeletingDestructor_4849c0, (void *self, uint32_t flags)) {
    CALL_THIS(0x4852f0, self);
    if (flags & 1) {
        CALL_CDECL(0x54a2d0, self);
    }
    return self;
}
