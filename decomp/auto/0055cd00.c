#include "../decomp.h"

/* returns a bool: forwards to the object at this+0x20 through vtable slot 5, false when absent */
GAME_FN(0x55cd00, THISCALL, uint8_t, Obj_ForwardCheck_55cd00, (uint8_t *self)) {
    uint8_t *obj = (uint8_t *)(uintptr_t)FIELD(uint32_t, self, 0x20);
    uint8_t **vtbl;
    if (obj == NULL) {
        return 0;
    }
    vtbl = *(uint8_t ***)obj;
    return (uint8_t)CALL_THIS((uint32_t)(uintptr_t)vtbl[5], obj);
}
