#include "../decomp.h"

/* constructor: sets two bytes from args, and creates a list sentinel node (shared global head node, refcount-like counter at Sound_SetNilUsers) */
GAME_FN(0x55ef40, THISCALL, uint8_t *, SoundSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t dummy = 0;
    uint32_t *p;
    uint32_t *head;
    uint32_t *node;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, &dummy);
    if (GAME_VAR(uint32_t *, ADDR(Sound_SetNil)) == 0) {
        p = (uint32_t *)CALL(Mem_Alloc, 0x14);
        p[1] = 0;
        p[4] = 1;
        GAME_VAR(uint32_t *, ADDR(Sound_SetNil)) = p;
        p[0] = 0;
        GAME_VAR(uint32_t *, ADDR(Sound_SetNil))[2] = 0;
    }
    Sound_SetNilUsers = Sound_SetNilUsers + 1;
    head = GAME_VAR(uint32_t *, ADDR(Sound_SetNil));
    node = (uint32_t *)CALL(Mem_Alloc, 0x14);
    node[1] = (uint32_t)head;
    node[4] = 0;
    FIELD(uint32_t *, self, 4) = node;
    FIELD(uint32_t, self, 0xc) = 0;
    node[0] = (uint32_t)node;
    node = FIELD(uint32_t *, self, 4);
    node[2] = (uint32_t)node;
    CALL_THIS(AT_CritSec_Leave, &dummy);
    return self;
}
