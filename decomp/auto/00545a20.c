#include "../pixels.h"

/* constructor: sets two bytes, then creates the sentinel head node of an embedded tree/list, allocating the shared head on first use */
GAME_FN(0x545a20, THISCALL, uint8_t *, SpareTree_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t lock;
    uint32_t zero = 0;
    uint32_t *node;
    uint32_t *head;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, &lock);
    if (GAME_VAR(uint32_t *, ADDR(SpareTree_Nil)) == NULL) {
        node = (uint32_t *)CALL(Mem_Alloc, 0x14);
        node[1] = zero;
        node[4] = 1;
        GAME_VAR(uint32_t *, ADDR(SpareTree_Nil)) = node;
        node[0] = zero;
        GAME_VAR(uint32_t *, ADDR(SpareTree_Nil))[2] = zero;
    }
    GAME_VAR(uint32_t, ADDR(SpareTree_NilUsers)) = GAME_VAR(uint32_t, ADDR(SpareTree_NilUsers)) + 1;
    head = GAME_VAR(uint32_t *, ADDR(SpareTree_Nil));
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)head;
    node[4] = zero;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = zero;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, &lock);
    return self;
}
