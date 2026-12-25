#include "../decomp.h"

/* scalar deleting destructor: runs destructor and optionally frees the object */
GAME_FN(0x43f500, THISCALL, uint32_t, OkDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(OkDialog_Destruct, self);
    if ((flags & 1) != 0) {
        CALL(Mem_Free, self);
    }
    return self;
}
