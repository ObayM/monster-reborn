#include "../decomp.h"

/* forwards the register argument to the source's vtable 0x10 method and the stack argument to its 0x14 method,
   with the vtable pointer left in EDX as in the original */
GAME_FN(0x492390, FASTCALL, uint8_t, PcmReader_Seek, (void *self, uint32_t arg_edx, uint32_t arg_stack)) {
    void *source = FIELD(void *, self, -0xc);
    uint32_t *vtbl = *(uint32_t **)source;
    CALL_FAST(vtbl[4], source, arg_edx);
    source = FIELD(void *, self, -0xc);
    vtbl = *(uint32_t **)source;
    CALL_FAST(vtbl[5], source, (uint32_t)vtbl, arg_stack);
    return 1;
}
