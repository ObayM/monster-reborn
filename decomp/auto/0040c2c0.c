#include "../types/std.h"

/* sets the vtable pointer of an object */
GAME_FN(0x40c2c0, THISCALL, void, SharedRef_DestructBase, (void *self)) {
    ((SharedRef *)self)->vtbl = ADDR(BaseRef_Vtable);
}
