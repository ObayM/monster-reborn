#include "../decomp.h"

/* installs the vtable pointer for this object */
GAME_FN(0x5477c0, THISCALL, void, PadDevice_Destruct, (uint32_t *self)) {
    *self = ADDR(PadDevice_Vtable);
}
