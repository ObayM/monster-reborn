#include "../decomp.h"

/* constructs a container node: allocates a 0x70-byte sentinel object and sets up a self-linked circular list head */
GAME_FN(0x47b5c0, STDCALL, void, TextLayoutFactory_CreateStyle, (uint32_t *self)) {
    uint32_t *p = (uint32_t *)CALL(Mem_Alloc, 0x70);
    if (p) {
        CALL_FAST(AT_TextStyle_Init, (uint32_t)p, 0);
        p[0] = ADDR(TextStyle_Vtable);
        p[4] = 0;
    }
    self[1] = (uint32_t)p;
    self[0] = 0x5da904;
    self[3] = (uint32_t)self;
    self[2] = (uint32_t)self;
}
