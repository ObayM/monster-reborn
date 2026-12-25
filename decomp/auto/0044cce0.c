#include "../decomp.h"

/* initializes an object: sets its vtable pointer and clears a global flag, optionally freeing it */
GAME_FN(0x44cce0, THISCALL, uint32_t *, DuelTransition_Delete, (uint32_t *self, uint32_t flag)) {
    uint8_t al = (uint8_t)flag;
    self[0] = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
    if ((al & 1) != 0) {
        CALL(Mem_Free, (uint32_t)self);
    }
    return self;
}
