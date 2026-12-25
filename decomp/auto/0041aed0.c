#include "../decomp.h"

/* sets the object's vtable pointer */
GAME_FN(0x41aed0, THISCALL, void, TextLayoutRef_DestructBase, (void *self)) {
    *(uint32_t *)self = ADDR(TextLayoutRef_BaseVtable);
}
