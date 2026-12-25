#include "../decomp.h"

/* scalar deleting destructor: destroys the object, frees it when flag bit 0 is set, returns this */
GAME_FN(0x486f50, THISCALL, uint32_t, TributeMark_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TributeMark_Destruct, self);
    if ((uint8_t)flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
