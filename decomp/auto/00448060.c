#include "../decomp.h"

/* scalar deleting destructor: runs the destructor then frees the object when the low flag bit is set */
GAME_FN(0x448060, THISCALL, uint32_t, Button_Delete, (uint32_t self, uint8_t flags)) {
    CALL(Button_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
