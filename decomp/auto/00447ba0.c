#include "../decomp.h"

/* initializes a list node and links it into the container's node chain when one exists */
GAME_FN(0x447ba0, THISCALL, uint8_t *, Button_GetInput, (uint8_t *self, uint8_t *node)) {
    uint8_t *list = self + 0x9c;
    uint32_t link;

    FIELD(uint32_t, node, 0x0) = ADDR(SharedRef_InputVtable);

    if (FIELD(uint32_t, list, 0x8) != 0) {
        FIELD(uint32_t, node, 0x8) = (uint32_t)(uintptr_t)list;
        link = FIELD(uint32_t, list, 0xc);
        FIELD(uint32_t, node, 0xc) = link;
        link = FIELD(uint32_t, list, 0xc);
        FIELD(uint32_t, (uint8_t *)(uintptr_t)link, 0x8) = (uint32_t)(uintptr_t)node;
        FIELD(uint32_t, list, 0xc) = (uint32_t)(uintptr_t)node;
        FIELD(uint32_t, node, 0x4) = FIELD(uint32_t, list, 0x4);
    } else {
        FIELD(uint32_t, node, 0x8) = 0;
        FIELD(uint32_t, node, 0xc) = 0;
        FIELD(uint32_t, node, 0x4) = FIELD(uint32_t, list, 0x4);
    }

    return node;
}
