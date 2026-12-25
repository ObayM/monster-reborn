#include "../decomp.h"

/* scalar deleting destructor: runs the base constructor/init, frees the object when the low flag bit is set */
GAME_FN(0x46c5d0, THISCALL, uint32_t, TrunkPanel_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TrunkPanel_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
