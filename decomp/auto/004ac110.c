#include "../decomp.h"

/* calls one of two vtable methods depending on the flag at 0x55; always returns 0 */
GAME_FN(0x4ac110, THISCALL, uint32_t, Surface_ApplyKeyColor, (uint8_t *self)) {
    uint32_t *vtbl = *(uint32_t **)self;
    if (FIELD(uint8_t, self, 0x55) != 0) {
        CALL_THIS(vtbl[0x64 / 4], self, FIELD(uint32_t, self, 0x5c), FIELD(uint32_t, self, 0x60));
        return 0;
    }
    CALL_THIS(vtbl[0x70 / 4], self, FIELD(uint32_t, self, 0x58));
    return 0;
}
