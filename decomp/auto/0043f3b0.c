#include "../types/popup.h"

/* the deleting destructor: destroys the dialog and frees it when asked to */
GAME_FN(0x43f3b0, THISCALL, uint32_t, Dialog_Delete, (Dialog *self, uint32_t flags)) {
    CALL(Dialog_Destruct, self);
    if (flags & 1)
        CALL(Mem_Free, self);
    return (uint32_t)self;
}
