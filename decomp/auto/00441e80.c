#include "../decomp.h"

/* scalar deleting destructor: run destructor body, optionally free memory, return this */
GAME_FN(0x441e80, THISCALL, uint32_t, TypeDialog_Delete, (uint32_t self, uint32_t flags)) {
    CALL(TypeDialog_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}
