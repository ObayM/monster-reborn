#include "../decomp.h"

/* returns an (x,y) position: from the object at +0x9c plus offsets +0xa8/+0xac when flag +0xb8 is set, else from the stored values at +0xa0/+0xa4 */
GAME_FN(0x4618f0, THISCALL, void, sub_4618f0_4618f0, (uint8_t *self, uint32_t *outA, uint32_t *outB)) {
    uint32_t a, b;
    if (FIELD(uint8_t, self, 0xb8) != 0) {
        uint32_t *obj = FIELD(uint32_t *, self, 0x9c);
        uint32_t fn = ((uint32_t *)obj[0])[1];
        CALL_THIS(fn, obj, &a, &b);
        *outA = FIELD(uint32_t, self, 0xa8) + a;
        *outB = FIELD(uint32_t, self, 0xac) + b;
        return;
    }
    *outA = FIELD(uint32_t, self, 0xa0);
    *outB = FIELD(uint32_t, self, 0xa4);
}
