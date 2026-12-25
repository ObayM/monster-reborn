#include "../decomp.h"

/* constructs a tree/map container: stores two bytes, allocates a sentinel head node (creating the shared nil node on first use) */
GAME_FN(0x48ec60, THISCALL, uint8_t *, PluginSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy = 0;
    uint32_t nil, node;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL(CritSec_Enter, &dummy);
    if (PluginSet_Nil == 0) {
        uint32_t p = CALL(Mem_Alloc, 0x20);
        FIELD(uint32_t, p, 4) = 0;
        FIELD(uint32_t, p, 0x1c) = 1;
        PluginSet_Nil = p;
        FIELD(uint32_t, p, 0) = 0;
        FIELD(uint32_t, PluginSet_Nil, 8) = 0;
    }
    PluginSet_NilUsers = PluginSet_NilUsers + 1;
    nil = PluginSet_Nil;
    node = CALL(Mem_Alloc, 0x20);
    FIELD(uint32_t, node, 4) = nil;
    FIELD(uint32_t, node, 0x1c) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(AT_CritSec_Leave, &dummy);
    return self;
}
