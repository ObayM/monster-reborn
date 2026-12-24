#include "../decomp.h"

/* sets an object's vtable pointer */
GAME_FN(0x44cd10, THISCALL, void, Object_SetVtbl_44cd10, (void *self)) {
    FIELD(uint32_t, self, 0x00) = 0x5db230;
}
