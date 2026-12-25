#include "../decomp.h"

/* Constructs a tree/map container: stores two bytes, allocates a sentinel head node (creating the shared nil node on first use) */
GAME_FN(0x48ec60, THISCALL, uint8_t *, PluginSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard = 0;
    uint32_t nil;
    uint8_t *node;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;

    CALL(CritSec_Enter, &guard);
    if (PluginSet_Nil == 0) {
        node = (uint8_t *)CALL(Mem_Alloc, 0x20);
        FIELD(uint32_t, node, 4) = 0;
        FIELD(uint32_t, node, 0x1c) = 1;
        PluginSet_Nil = (uint32_t)node;
        FIELD(uint32_t, node, 0) = 0;
        FIELD(uint32_t, PluginSet_Nil, 8) = 0;
    }
    PluginSet_NilUsers += 1;
    nil = PluginSet_Nil;

    node = (uint8_t *)CALL(Mem_Alloc, 0x20);
    FIELD(uint32_t, node, 4) = nil;
    FIELD(uint32_t, node, 0x1c) = 0;
    FIELD(uint32_t, self, 4) = (uint32_t)node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = (uint32_t)node;
    node = (uint8_t *)FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = (uint32_t)node;

    CALL_THIS(AT_CritSec_Leave, &guard);
    return self;
}
