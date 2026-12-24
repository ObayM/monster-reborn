#include "../decomp.h"

/* calls virtual getters at slots 0x2c and 0x28, storing their low bytes to the out pointers and returning the second getter's full EAX */
GAME_FN(0x40fa60, THISCALL, uint32_t, Obj_GetTwoBytes_40fa60, (void *self, uint8_t *out_a, uint8_t *out_b)) {
    uint32_t *volatile *vpp = (uint32_t *volatile *)self;
    uint32_t *vtbl = *vpp;
    uint32_t r = CALL_THIS(vtbl[0x2c / 4], self);
    *out_a = (uint8_t)r;
    vtbl = *vpp;
    r = CALL_THIS(vtbl[0x28 / 4], self);
    *out_b = (uint8_t)r;
    return r;
}
