#include "../decomp.h"

/* append a node to a list container (tail at this+0x10), with node[1] set to the head field at this+8 */
GAME_FN(0x41c190, THISCALL, uint32_t, Control_GetMouse, (uint32_t this_, uint32_t *node)) {
    uint32_t l = this_ + 4;
    node[0] = ADDR(SharedRef_MouseVtable);
    if (FIELD(uint32_t, l, 8) != 0) {
        node[2] = l;
        node[3] = FIELD(uint32_t, l, 0xc);
        FIELD(uint32_t, FIELD(uint32_t, l, 0xc), 8) = (uint32_t)node;
        FIELD(uint32_t, l, 0xc) = (uint32_t)node;
        node[1] = FIELD(uint32_t, l, 4);
        return (uint32_t)node;
    }
    node[2] = 0;
    node[3] = 0;
    node[1] = FIELD(uint32_t, l, 4);
    return (uint32_t)node;
}
