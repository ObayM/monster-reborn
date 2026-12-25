#include "../decomp.h"

/* forwards the fastcall register argument to the vtable 0x10 method of the object at self-0xc,
   then the stack argument to the vtable 0x14 method (with the vtable pointer left in EDX as in the original) */
GAME_FN(0x492390, FASTCALL, uint8_t, PcmReader_Seek, (void *self, uint32_t arg_edx, uint32_t arg_stack)) {
    void *obj = FIELD(void *, self, -0xc);
    uint32_t *vtbl = *(uint32_t **)obj;
    CALL_FAST(vtbl[4], obj, arg_edx);
    obj = FIELD(void *, self, -0xc);
    vtbl = *(uint32_t **)obj;
    CALL_FAST(vtbl[5], obj, (uint32_t)vtbl, arg_stack);
    return 1;
}
