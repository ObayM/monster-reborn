#include "../decomp.h"

/* constructor: copies two flag bytes and builds the list header, creating the shared nil node on first use */
GAME_FN(0x55ef40, THISCALL, uint8_t *, SoundSet_Construct, (uint8_t *self, uint8_t *a, uint8_t *b)) {
    uint32_t critsec = 0;
    uint32_t *head;
    uint32_t *node;

    self[0] = *b;
    self[1] = *a;
    self[8] = 0;
    CALL(CritSec_Enter, &critsec);
    if (GAME_VAR(uint32_t *, ADDR(Sound_SetNil)) == 0) {
        uint32_t *nil = (uint32_t *)CALL(Mem_Alloc, 0x14);
        nil[1] = 0;
        nil[4] = 1;
        GAME_VAR(uint32_t *, ADDR(Sound_SetNil)) = nil;
        nil[0] = 0;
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
    CALL_THIS(AT_CritSec_Leave, &critsec);
    return self;
}
