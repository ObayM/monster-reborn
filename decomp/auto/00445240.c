#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when the delete flag is set */
GAME_FN(0x445240, THISCALL, uint32_t, ScalarDeletingDtor_445240, (uint32_t self, uint32_t flags)) {
    CALL(CleanupObject_445260, self);
    if (flags & 1) {
        CALL(sub_54a2d0, self);
    }
    return self;
}
