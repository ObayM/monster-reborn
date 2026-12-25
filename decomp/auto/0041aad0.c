#include "../decomp.h"

/* destructor: sets vtable, destroys member at +0x80, then calls base destructor */
GAME_FN(0x41aad0, THISCALL, uint32_t, TextSprite_Destruct, (uint32_t *self)) {
    *self = (ADDR(TextLayoutRef_BaseVtable) + 0x30);
    CALL(Font_Destruct, (uint8_t *)self + 0x80);
    return CALL(Surface_Destruct, self);
}
