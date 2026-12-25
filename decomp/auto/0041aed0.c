#include "../types/card_info.h"

/* sets the object's vtable pointer to the base class's */
GAME_FN(0x41aed0, THISCALL, void, TextLayoutRef_DestructBase, (TextLayoutRef *self)) {
    self->vtbl = ADDR(TextLayoutRef_BaseVtable);
}
