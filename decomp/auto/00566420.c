#include "../decomp.h"

/* One more key of a device for this action. */
GAME_FN(0x566420, THISCALL, uint32_t, KeyBindings_Add, (uint32_t self, uint32_t index, uint32_t a, uint32_t b)) {
    uint32_t *node = (uint32_t *)CALL(Mem_Alloc, 8);
    node[0] = a;
    node[1] = b;
    return CALL_FAST(AT_KeyBindings_Append, self + (index << 4) + 0x48, b, node);
}
