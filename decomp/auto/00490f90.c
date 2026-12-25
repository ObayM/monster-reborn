#include "../decomp.h"

/* initializes a 16-byte list node and links it into the owner's cyclic list */
GAME_FN(0x490f90, THISCALL, uint32_t, Music_GetFactory, (uint8_t *self, uint8_t *node)) {
    uint8_t *base = (uint8_t *)((uint32_t)self - *(uint32_t *)(self - 4) - 0x4cu);
    uint32_t nonempty = *(uint32_t *)(base + 8);
    *(uint32_t *)node = ADDR(SharedRef_AudioFactoryVtable);
    if (nonempty != 0) {
        *(uint32_t *)(node + 8) = (uint32_t)base;
        uint32_t t = *(uint32_t *)(base + 0xc);
        *(uint32_t *)(node + 0xc) = t;
        uint32_t p = *(uint32_t *)(base + 0xc);
        *(uint32_t *)((uint8_t *)p + 8) = (uint32_t)node;
        *(uint32_t *)(base + 0xc) = (uint32_t)node;
        uint32_t v = *(uint32_t *)(base + 4);
        *(uint32_t *)(node + 4) = v;
    } else {
        *(uint32_t *)(node + 8) = 0;
        *(uint32_t *)(node + 0xc) = 0;
        uint32_t v = *(uint32_t *)(base + 4);
        *(uint32_t *)(node + 4) = v;
    }
    return (uint32_t)node;
}
