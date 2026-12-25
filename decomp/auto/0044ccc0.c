#include "../decomp.h"

/* constructor: installs the vtable and clears a global flag */
GAME_FN(0x44ccc0, THISCALL, void, DuelTransition_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(DuelTransition_Vtable);
    DuelTransition_Instance = 0;
}
