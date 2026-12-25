#include "../decomp.h"

/* allocates an 8-byte node {a, b} and passes it to the sub-object at this + 0x48 + index*16 */
GAME_FN(0x566420, THISCALL, uint32_t, sub_566420, (uint32_t self, uint32_t index, uint32_t a, uint32_t b)) {
    uint32_t *node = (uint32_t *)CALL(new_54a1d0, 8);
    node[0] = a;
    node[1] = b;
    return CALL_FAST(AT_sub_566500, self + (index << 4) + 0x48, b, node);
}
