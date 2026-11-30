#include "../decomp.h"

/* vtable[2](idx, -1) check; on zero result clear slot in array at +0x28 and return field of 8-byte entry at +0x60 */
GAME_FN(0x560190, THISCALL, uint32_t, sub_560190, (void *self, uint32_t idx)) {
    uint32_t *vtbl = *(uint32_t **)self;
    uint32_t r = CALL_THIS(vtbl[2], self, idx, 0xffffffff);
    if (r != 0) {
        return 0;
    }
    FIELD(uint32_t, FIELD(uint32_t, self, 0x28), idx * 4) = 0;
    return FIELD(uint32_t, FIELD(uint32_t, self, 0x60), idx * 8 + 4);
}
