#include "../decomp.h"

/* sets an object's vtable pointer */
GAME_FN(0x44cd10, THISCALL, void, DuelPointer_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0x00) = ADDR(DuelPointer_Vtable);
}
