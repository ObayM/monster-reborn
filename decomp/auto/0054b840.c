#include "../decomp.h"

/* forwards the call to the virtual member function at vtable offset 0x58 of the object at self+8 */
GAME_FN(0x54b840, THISCALL, uint32_t, MovieRef_GetField12E, (void *self)) {
    void *obj = (void *)(uintptr_t)FIELD(uint32_t, self, 0x08);
    void *vtbl = (void *)(uintptr_t)FIELD(uint32_t, obj, 0x00);
    uint32_t fn = FIELD(uint32_t, vtbl, 0x58);
    return CALL_THIS(fn, obj);
}
