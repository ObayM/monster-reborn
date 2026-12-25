#include "../decomp.h"

/* Prepares a timer set: copies two flag bytes, then under the global critical section creates
 * the shared Nil sentinel (once) and an empty root node whose children point at itself. */
GAME_FN(0x565450, THISCALL, uint8_t *, TimerSet_Init, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t guard[2];
    uint32_t *nil;
    uint32_t *parent;
    uint32_t *node;

    guard[0] = 0;
    FIELD(uint8_t, self, 0) = *b;
    FIELD(uint8_t, self, 1) = *a;
    FIELD(uint8_t, self, 8) = 0;
    CALL(CritSec_Enter, guard);
    if (TimerSet_Nil == NULL) {
        nil = (uint32_t *)CALL(Mem_Alloc, 0x14);
        nil[1] = 0;
        nil[4] = 1;
        TimerSet_Nil = (uint32_t)nil;
        nil[0] = 0;
        ((uint32_t *)TimerSet_Nil)[2] = 0;
    }
    TimerSet_NilRefs++;
    parent = (uint32_t *)TimerSet_Nil;
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)parent;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    FIELD(uint32_t *, self, 4)[2] = (uint32_t)FIELD(uint32_t *, self, 4);
    CALL_THIS(AT_CritSec_Leave, guard);
    return self;
}
