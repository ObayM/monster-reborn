#include "../decomp.h"

/* scalar deleting destructor: runs the base destructor, then frees if the delete flag is set */
GAME_FN(0x479f70, THISCALL, uint32_t, TextKeys_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TextInput_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
