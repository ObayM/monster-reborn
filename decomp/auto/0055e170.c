#include "../decomp.h"

/* links a node into the doubly-linked list at this+0x28 (sentinel), initializing its vtable and owner fields */
GAME_FN(0x55e170, THISCALL, uint32_t, Sound_GetSource, (uint32_t *self, uint32_t *node)) {
    uint32_t base = (uint32_t)self + 0x28;
    node[0] = ADDR(SharedRef_AudioFactoryVtable);
    if (FIELD(uint32_t, self, 0x30) != 0) {
        uint32_t t;
        node[2] = base;
        t = FIELD(uint32_t, self, 0x34);
        node[3] = t;
        FIELD(uint32_t, (void *)t, 0x8) = (uint32_t)node;
        FIELD(uint32_t, self, 0x34) = (uint32_t)node;
        node[1] = FIELD(uint32_t, self, 0x2c);
    } else {
        node[2] = 0;
        node[3] = 0;
        node[1] = FIELD(uint32_t, self, 0x2c);
    }
    return (uint32_t)node;
}
