#include "../decomp.h"

/* Initializes a subobject, overwrites a vtable pointer, then calls another initializer. */
GAME_FN(0x47c1d0, THISCALL, uint32_t, JapaneseTextBox_Destruct, (uint8_t *self)) {
    CALL(Surface_Destruct, (uint8_t *)((uint32_t)self + 0x3d4));
    {
        uint32_t layout = (self != 0) ? (uint32_t)self + 0x3c4 : 0;
        *(volatile uint32_t *)layout = ADDR(TextLayoutRef_BaseVtable);
    }
    return CALL(Text_Destroy, self);
}
