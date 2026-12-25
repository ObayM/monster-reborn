#include "../decomp.h"

/* Computes an (x,y) pair: when flag +0xb8 is set, gets it from object +0x9c via vtable[1] and adds +0xa8/+0xac; otherwise returns stored +0xa0/+0xa4. */
GAME_FN(0x4618f0, THISCALL, void, Panel_GetPosition, (uint8_t *self, uint32_t *outA, uint32_t *outB)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    if (FIELD(uint8_t, self, 0xb8) != 0) {
        uint32_t *obj = FIELD(uint32_t *, self, 0x9c);
        uint32_t vtbl = obj[0];
        uint32_t fn = ((uint32_t *)vtbl)[1];
        CALL_THIS(fn, obj, (uint32_t *)(frame + 0x4), (uint32_t *)(frame + 0x8));
        *outA = FIELD(uint32_t, self, 0xa8) + *(uint32_t *)(frame + 0x4);
        *outB = FIELD(uint32_t, self, 0xac) + *(uint32_t *)(frame + 0x8);
        return;
    }
    *outA = FIELD(uint32_t, self, 0xa0);
    *outB = FIELD(uint32_t, self, 0xa4);
}
