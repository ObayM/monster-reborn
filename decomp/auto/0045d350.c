#include "../decomp.h"

/* constructor: stores two bytes and allocates a sentinel node in a global tree/list (head created lazily) */
GAME_FN(0x45d350, THISCALL, uint32_t, ObjectSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t critsec[2] = {0, 0};
    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, critsec);
    if (ObjectSet_Nil == 0) {
        uint32_t nil = CALL(Mem_Alloc, 0x14);
        FIELD(uint32_t, nil, 4) = 0;
        FIELD(uint32_t, nil, 0x10) = 1;
        ObjectSet_Nil = nil;
        FIELD(uint32_t, ObjectSet_Nil, 0) = 0;
        FIELD(uint32_t, ObjectSet_Nil, 8) = 0;
    }
    ObjectSet_NilUsers = ObjectSet_NilUsers + 1;

    uint32_t head = ObjectSet_Nil;
    uint32_t node = CALL(Mem_Alloc, 0x14);
    FIELD(uint32_t, node, 4) = head;
    FIELD(uint32_t, node, 0x10) = 0;
    FIELD(uint32_t, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    FIELD(uint32_t, node, 0) = node;
    node = FIELD(uint32_t, self, 4);
    FIELD(uint32_t, node, 8) = node;
    CALL_THIS(AT_CritSec_Leave, critsec);
    return (uint32_t)self;
}
