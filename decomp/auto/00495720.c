#include "../decomp.h"

/* constructs an object from two bytes and allocates its sentinel list node (shared head node created lazily) */
GAME_FN(0x495720, THISCALL, uint32_t, ComMap_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy[2];
    uint32_t head, node, cnt;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL(CritSec_Enter, &dummy[0]);
    if (ComMap_Nil == 0) {
        uint32_t n = CALL(Mem_Alloc, 0x18);
        FIELD(uint32_t, n, 4) = 0;
        FIELD(uint32_t, n, 0x14) = 1;
        ComMap_Nil = n;
        FIELD(uint32_t, n, 0) = 0;
        FIELD(uint32_t, ComMap_Nil, 8) = 0;
    }
    cnt = ComMap_NilUsers;
    cnt++;
    ComMap_NilUsers = cnt;
    head = ComMap_Nil;
    node = CALL(Mem_Alloc, 0x18);
    FIELD(uint32_t, node, 4) = head;
    FIELD(uint32_t, node, 0x14) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(AT_CritSec_Leave, &dummy[0]);
    return (uint32_t)self;
}
