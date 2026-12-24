#include "../decomp.h"

/* forwards six arguments to the virtual method at offset 4 of the object stored at this+8 */
typedef struct Forwarder Forwarder;
struct Forwarder {
    uint32_t pad0;   /* 0x00 */
    uint32_t pad4;   /* 0x04 */
    void *target;    /* 0x08 */
};
_Static_assert(offsetof(Forwarder, target) == 8, "Forwarder");

GAME_FN(0x45b1c0, THISCALL, uint32_t, Forwarder_ForwardCall_45b1c0,
        (Forwarder *self, uint32_t a1, uint32_t a2, uint32_t a3,
         uint32_t a4, uint32_t a5, uint32_t a6)) {
    void *target = self->target;
    uint32_t *vtbl = *(uint32_t **)target;
    return CALL_THIS(vtbl[1], target, a1, a2, a3, a4, a5, a6);
}
