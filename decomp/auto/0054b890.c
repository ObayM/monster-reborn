#include "../decomp.h"

/* tail-forwards to the virtual method at vtable offset 0x64, keeping ECX=this->field_0x08 and the caller's EDX */
GAME_FN(0x54b890, FASTCALL, uint32_t, VirtualCall_64_54b890, (uint8_t *self, uint32_t edx)) {
    uint32_t obj = *(uint32_t *)(self + 8);
    uint32_t vtable = *(uint32_t *)obj;
    uint32_t fn = *(uint32_t *)(vtable + 0x64);
    return CALL_FAST(fn, obj, edx);
}
