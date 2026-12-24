#include "../decomp.h"

/* destructor: resets vtable, releases a global singleton when the refcount hits zero, destroys members */
typedef struct Obj_463a40 Obj_463a40;
struct Obj_463a40 {
    uint32_t vtbl; /* 0x00 */
};
_Static_assert(offsetof(Obj_463a40, vtbl) == 0, "Obj_463a40");

GAME_FN(0x463a40, THISCALL, uint32_t, Obj_Destroy_463a40, (Obj_463a40 *self)) {
    self->vtbl = 0x5db800;
    GAME_VAR(int32_t, 0x5f33a4) = GAME_VAR(int32_t, 0x5f33a4) - 1;
    if (GAME_VAR(int32_t, 0x5f33a4) == 0 && GAME_VAR(uint32_t, 0x5f3380) != 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3380);
        uint32_t vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vtbl + 0x34), obj, 1);
        GAME_VAR(uint32_t, 0x5f3380) = 0;
    }
    CALL_THIS(0x4a9db0, (uint32_t *)((uint8_t *)self + 0x10));
    return CALL_THIS(0x45cfe0, (uint32_t *)self);
}
