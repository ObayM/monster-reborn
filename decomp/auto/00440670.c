#include "../types/dialogs.h"

/* runs the object's destructor body, then frees it if the deleting flag is set */
GAME_FN(0x440670, THISCALL, uint32_t, PositionDialog_Delete, (PositionDialog *self, uint32_t flags)) {
    CALL(PositionDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
