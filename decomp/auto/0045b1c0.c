#include "../types/std.h"

/* forwards six arguments to the virtual method at vtable offset 4 of the object held at this+8 */
typedef struct Forwarder Forwarder;
struct Forwarder {
    uint32_t pad0;   /* 0x00 */
    uint32_t pad4;   /* 0x04 */
    void *target;    /* 0x08 */
};
_Static_assert(offsetof(Forwarder, target) == 8, "Forwarder");

GAME_FN(0x45b1c0, THISCALL, uint32_t, Holder_CallSlot04,
        (Forwarder *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    return VCALL(self->target, 0x04, a1, a2, a3, a4, a5, a6);
}
