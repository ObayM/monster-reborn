#include "../decomp.h"

/* removes every node whose value (+8) equals the argument from a circular list under a critical section */
GAME_FN(0x567360, THISCALL, uint32_t, List_RemoveByValue, (uint8_t *self, uint32_t value)) {
    uint8_t *cs = self + 0xc;
    uint32_t *sentinel;
    uint32_t *node;
    CALL(CriticalSection_Enter, cs);
    sentinel = FIELD(uint32_t *, self, 4);
    node = (uint32_t *)sentinel[0];
    if (node != sentinel) {
        do {
            if (node[2] == value) {
                uint32_t *next = (uint32_t *)node[0];
                *(uint32_t *)node[1] = (uint32_t)next;
                FIELD(uint32_t, (uint8_t *)node[0], 4) = node[1];
                CALL(sub_54a2d0, node);
                FIELD(int32_t, self, 8) = FIELD(int32_t, self, 8) - 1;
                node = next;
            } else {
                node = (uint32_t *)node[0];
            }
        } while (node != FIELD(uint32_t *, self, 4));
    }
    return CALL(CriticalSection_Leave, cs);
}
