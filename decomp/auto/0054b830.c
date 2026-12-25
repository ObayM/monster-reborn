#include "../decomp.h"

/* tail-calls the virtual method at vtable offset 0x30 on the object referenced at this+8,
   forwarding the two stack arguments untouched */
GAME_FN(0x54b830, THISCALL, uint32_t, MovieRef_GetDuration, (uint8_t *self, uint32_t a, uint32_t b)) {
    void *obj = (void *)FIELD(uint32_t, self, 8);
    uint32_t *vtbl = *(uint32_t **)obj;
    return CALL_THIS(vtbl[0x30 / 4], obj, a, b);
}
