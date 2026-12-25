#include "../decomp.h"

/* Clears three fields, then forwards an argument to a virtual method on the object at offset 0x0c. */
GAME_FN(0x48fed0, THISCALL, uint32_t, StreamBuffer_Rewind, (uint8_t *self, uint32_t arg)) {
    uint32_t obj;

    *(uint32_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x14) = 0;
    *(uint32_t *)(self + 0x18) = 0;

    obj = *(uint32_t *)(self + 0xc);
    return CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x18), (void *)obj, arg);
}
