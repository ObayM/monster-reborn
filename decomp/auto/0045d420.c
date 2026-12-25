#include "../decomp.h"

/* constructor: stores two bytes, then allocates a sentinel node for a list, creating the shared global head node on first use */
GAME_FN(0x45d420, THISCALL, uint8_t *, ObjectList_ConstructSetBody, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard = 0;
    uint32_t *head;
    uint32_t *node;
    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, &guard);
    if (GAME_VAR(uint32_t *, ADDR(DwordMap_Nil)) == (uint32_t *)0) {
        uint32_t *h = (uint32_t *)CALL(Mem_Alloc, 0x14);
        h[1] = 0;
        h[4] = 1;
        GAME_VAR(uint32_t *, ADDR(DwordMap_Nil)) = h;
        h[0] = 0;
        GAME_VAR(uint32_t *, ADDR(DwordMap_Nil))[2] = 0;
    }
    ObjectList_NilUsers = ObjectList_NilUsers + 1;
    head = GAME_VAR(uint32_t *, ADDR(DwordMap_Nil));
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)head;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, &guard);
    return self;
}
