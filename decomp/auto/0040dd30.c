#include "../decomp.h"

/* links a node onto the circular list whose sentinel lives at this+0x4c (detaches it if the list is empty) */
GAME_FN(0x40dd30, THISCALL, uint32_t, ImageList_GetRef, (uint8_t *self, uint32_t *node)) {
    uint32_t *hdr = (uint32_t *)(self + 0x4c);
    node[0] = ADDR(SharedRef_ImageVtable);
    if (hdr[2] != 0) {
        node[2] = (uint32_t)hdr;
        node[3] = hdr[3];
        *(uint32_t *)(hdr[3] + 8) = (uint32_t)node;
        hdr[3] = (uint32_t)node;
        node[1] = hdr[1];
    } else {
        node[2] = 0;
        node[3] = 0;
        node[1] = hdr[1];
    }
    return (uint32_t)node;
}
