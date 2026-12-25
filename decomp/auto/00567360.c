#include "../decomp.h"

/* removes every node of the handler list whose object is the given one */
GAME_FN(0x567360, THISCALL, uint32_t, WindowHandlers_Remove, (uint8_t *self, uint32_t handler)) {
    uint8_t *cs = self + 0xc;
    CALL(Lockable_Enter, cs);
    uint32_t *sentinel = FIELD(uint32_t *, self, 4);
    uint32_t *node = (uint32_t *)sentinel[0];
    if (node != sentinel) {
        do {
            if (node[2] == handler) {
                uint32_t *next = (uint32_t *)node[0];
                *(uint32_t *)node[1] = (uint32_t)next;
                FIELD(uint32_t, (uint8_t *)node[0], 4) = node[1];
                CALL(Mem_Free, node);
                FIELD(int32_t, self, 8) = FIELD(int32_t, self, 8) - 1;
                node = next;
            } else {
                node = (uint32_t *)node[0];
            }
        } while (node != FIELD(uint32_t *, self, 4));
    }
    return CALL(Lockable_Leave, cs);
}
