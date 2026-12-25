#include "../decomp.h"

/* scalar deleting destructor: runs destructor and frees the object if the flag bit is set */
GAME_FN(0x413f30, THISCALL, uint32_t, AttackDisplay_Delete, (uint32_t *self, uint32_t flags)) {
    CALL(AttackDisplay_Destruct, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}
