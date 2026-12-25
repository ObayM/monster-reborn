#include "../decomp.h"

/* installs the vtable pointer for this object */
GAME_FN(0x5477c0, THISCALL, void, SetVtable_5477c0, (uint32_t *self)) {
    *self = STR(0x5dc8ec, "$<\\");
}
