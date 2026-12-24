#include "../decomp.h"

/* calls two virtual getters (slots 0x2c and 0x28) and stores their low bytes through the stack argument pointers */
GAME_FN(0x40fa60, THISCALL, uint32_t, Obj_GetTwoBytes_40fa60, (void *self, uint8_t *unused_out_a, uint8_t *unused_out_b)) {
    uint32_t *vtbl = *(uint32_t **)self;
    uint32_t a = CALL_THIS(vtbl[0x2c / 4], self);
    uint8_t *p = *(uint8_t * volatile *)((uint8_t *)guest_frame() + 0x8);
    *(volatile uint8_t *)p = (uint8_t)a;

    vtbl = *(uint32_t **)self;
    uint32_t b = CALL_THIS(vtbl[0x28 / 4], self);
    p = *(uint8_t * volatile *)((uint8_t *)guest_frame() + 0xc);
    *(volatile uint8_t *)p = (uint8_t)b;
    return b;
}
