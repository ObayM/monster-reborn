#include "../decomp.h"

/* scalar deleting destructor: run destructor, optionally free object, return this */
GAME_FN(0x43f960, THISCALL, uint32_t, YesNoDialog_Delete, (uint32_t self, uint8_t flags)) {
    CALL(YesNoDialog_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
