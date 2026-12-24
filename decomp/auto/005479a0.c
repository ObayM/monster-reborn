#include "../decomp.h"

/* Null-checks a member object and forwards one argument to its fourth virtual method. */
GAME_FN(0x5479a0, THISCALL, uint32_t, Object_ForwardVirtual3_5479a0, (void *self, uint32_t arg)) {
    uint32_t *obj = *(uint32_t **)((uint8_t *)self + 0x214);
    if (obj == NULL) {
        return 0;
    }
    uint32_t *vtbl = (uint32_t *)*obj;
    return CALL_THIS(vtbl[3], obj, arg);
}
