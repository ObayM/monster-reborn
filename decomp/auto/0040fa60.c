#include "../decomp.h"

/* calls two virtual getters (slots 0x2c and 0x28) and stores their low bytes through the output pointers */
GAME_FN(0x40fa60, THISCALL, void, Obj_GetTwoBytes_40fa60, (void *self, uint8_t *out_a, uint8_t *out_b)) {
    uint32_t *vtbl = *(uint32_t **)self;
    *out_a = (uint8_t)CALL_THIS(vtbl[0x2c / 4], self);
    vtbl = *(uint32_t **)self;
    *out_b = (uint8_t)CALL_THIS(vtbl[0x28 / 4], self);
}
