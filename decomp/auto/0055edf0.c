#include "../decomp.h"

/* Calls an interface method to obtain an object, returning -1 if absent or -2 if the call fails. */
GAME_FN(0x55edf0, THISCALL, uint32_t, QueryInterface_55edf0, (uint8_t *self)) {
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0);
    uint32_t *obj;
    uint32_t *vtable;
    uint32_t result;

    *slot = (uint32_t)(uintptr_t)self;
    obj = *(uint32_t **)(self + 4);
    if (obj == NULL) {
        return 0xffffffffu;
    }

    vtable = (uint32_t *)(*obj);
    result = CALL_STD(vtable[8], obj, slot);
    if (result != 0) {
        return 0xfffffffeu;
    }
    return *slot;
}
