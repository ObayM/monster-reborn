#include "../decomp.h"

/* checks whether two coordinates fall inside the bounds reported by the object's virtual method */
GAME_FN(0x496910, THISCALL, uint32_t, PointInRect_496910, (void *self, int32_t a, int32_t b)) {
    uint8_t *slot0 = (uint8_t *)guest_frame() + 0x0; /* [esp] after prologue: first out param */
    uint8_t *slot1 = (uint8_t *)guest_frame() + 0x4; /* [esp+4]: second out param */
    uint32_t vtbl = *(uint32_t *)self;
    uint32_t fn = *(uint32_t *)(vtbl + 0x38);

    /* the original passes pointers to its own stack slots, which the callee writes */
    CALL_THIS(fn, self, (uint32_t)slot0, (uint32_t)slot1);

    if (a < 0 || a >= *(int32_t *)slot0)
        return 0;
    if (b < 0 || b >= *(int32_t *)slot1)
        return 0;
    return 0xff;
}
