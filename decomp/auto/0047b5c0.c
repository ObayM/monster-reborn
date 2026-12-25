#include "../decomp.h"

/* constructs a container node: allocates a 0x70-byte sentinel style and sets up a self-linked circular list head */
GAME_FN(0x47b5c0, STDCALL, void, TextLayoutFactory_CreateStyle, (uint32_t *self)) {
    uint32_t *style = (uint32_t *)CALL(Mem_Alloc, 0x70);
    if (style) {
        CALL_FAST(AT_TextStyle_Init, (uint32_t)style, 0);
        style[0] = ADDR(TextStyle_Vtable);
        style[4] = 0;
    }
    self[1] = (uint32_t)style;
    self[0] = (ADDR(TextLayoutRef_BaseVtable) + 0x28);
    self[3] = (uint32_t)self;
    self[2] = (uint32_t)self;
}
