#include "../decomp.h"

/* constructor: stores two bytes, then allocates a sentinel node for a list, creating the shared global head node on first use */
GAME_FN(0x45d420, THISCALL, uint8_t *, ObjectList_ConstructSetBody, (uint8_t *self, uint8_t *value_a, uint8_t *value_b)) {
    uint32_t guard = 0;
    uint32_t *nil, *node;
    self[0] = *value_b;
    self[1] = *value_a;
    self[8] = 0;
    CALL(CritSec_Enter, &guard);
    if (DwordMap_Nil == 0) {
        nil = (uint32_t *)CALL(Mem_Alloc, 0x14);
        nil[1] = 0;
        nil[4] = 1;
        DwordMap_Nil = (uint32_t)nil;
        nil[0] = 0;
        ((uint32_t *)DwordMap_Nil)[2] = 0;
    }
    ObjectList_NilUsers++;
    nil = (uint32_t *)DwordMap_Nil;
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)nil;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, &guard);
    return self;
}
