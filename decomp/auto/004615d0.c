#include "../decomp.h"

/* allocates a 4-byte node holding a value and passes it to the method on the member at +0xdc */
GAME_FN(0x4615d0, THISCALL, void, Panel_AddButton, (uint32_t self, uint32_t value)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 4);
    if (node) {
        *node = value;
        CALL(Vector_PushNumberRef, self + 0xdc, (uint32_t)node);
        return;
    }
    CALL(Vector_PushNumberRef, self + 0xdc, 0);
}
