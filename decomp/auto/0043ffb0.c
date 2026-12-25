#include "../decomp.h"

/* destructor-style method: runs cleanup, optionally frees the object, returns this */
GAME_FN(0x43ffb0, THISCALL, uint32_t, ChoiceDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(ChoiceDialog_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
