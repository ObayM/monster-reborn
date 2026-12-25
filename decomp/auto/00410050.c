#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x410050, THISCALL, void, RunStamp_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(RunStamp_Vtable);
}
