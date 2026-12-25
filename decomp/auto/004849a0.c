#include "../decomp.h"

/* scalar deleting destructor: destroys the object, then frees it when the low flag bit is set */
GAME_FN(0x4849a0, THISCALL, uint32_t, BustUpScreen_Delete, (uint32_t self, uint32_t flags)) {
    CALL(BustUpScreen_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
