#include "../decomp.h"

/* forwards one argument to the virtual method at vtable offset 0x2c of the object stored at this+0x08 */
typedef struct FwdObj FwdObj;
struct FwdObj {
    void *vtbl;   /* 0x00 */
    void *field4; /* 0x04 */
    void *obj;    /* 0x08 */
};
_Static_assert(offsetof(FwdObj, obj) == 8, "FwdObj");

GAME_FN(0x54b800, THISCALL, uint32_t, FwdObj_ForwardMethod_54b800, (FwdObj *self, uint32_t arg)) {
    void *obj = self->obj;
    uint32_t vtbl = *(uint32_t *)obj;
    return CALL_THIS(*(uint32_t *)(vtbl + 0x2c), obj, arg);
}
