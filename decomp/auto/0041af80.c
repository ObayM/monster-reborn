#include "../decomp.h"

/* forwards three arguments to the virtual method at vtable offset 0x24 of the object at this+0x8 */
typedef struct Forwarder Forwarder;
struct Forwarder {
    uint32_t field_00; /* 0x00 */
    uint32_t field_04; /* 0x04 */
    void *target;      /* 0x08 */
};
_Static_assert(offsetof(Forwarder, target) == 0x08, "Forwarder");

GAME_FN(0x41af80, THISCALL, uint32_t, Forwarder_CallVirtual_41af80,
        (Forwarder *self, uint32_t arg1, uint32_t arg2, uint32_t arg3)) {
    uint32_t *vtbl = *(uint32_t **)self->target;
    return CALL_THIS(vtbl[9], self->target, arg1, arg2, arg3);
}
