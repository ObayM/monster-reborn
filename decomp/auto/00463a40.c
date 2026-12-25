#include "../decomp.h"

/* destructor: resets vtable, releases a global singleton when the refcount hits zero, destroys members */
typedef struct Obj_463a40 Obj_463a40;
struct Obj_463a40 {
    uint32_t vtbl; /* 0x00 */
};
_Static_assert(offsetof(Obj_463a40, vtbl) == 0, "Obj_463a40");

GAME_FN(0x463a40, THISCALL, uint32_t, Label_Destruct, (Obj_463a40 *self)) {
    self->vtbl = ADDR(Label_Vtable);
    GAME_VAR(int32_t, ADDR(Label_Users)) = GAME_VAR(int32_t, ADDR(Label_Users)) - 1;
    if (GAME_VAR(int32_t, ADDR(Label_Users)) == 0 && Label_Pictures != 0) {
        uint32_t obj = Label_Pictures;
        uint32_t vtbl = *(uint32_t *)obj;
        CALL_THIS(*(uint32_t *)(vtbl + 0x34), obj, 1);
        Label_Pictures = 0;
    }
    CALL(Surface_Destruct, (uint32_t *)((uint8_t *)self + 0x10));
    return CALL(ScreenObject_Destruct, (uint32_t *)self);
}
