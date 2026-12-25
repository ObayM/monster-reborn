#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when the delete flag is set */
GAME_FN(0x445240, THISCALL, uint32_t, Prize_Delete, (uint32_t self, uint32_t flags)) {
    CALL(Prize_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
