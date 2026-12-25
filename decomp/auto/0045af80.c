#include "../decomp.h"

/* forwards two arguments to a target object stored at offset 0x08 */
typedef struct ForwardTarget ForwardTarget;
struct ForwardTarget {
    uint8_t pad[8];      /* 0x00 */
    void *target;        /* 0x08 */
};
_Static_assert(offsetof(ForwardTarget, target) == 8, "ForwardTarget");

GAME_FN(0x45af80, THISCALL, uint32_t, Holder_SetColorAt, (ForwardTarget *self, int32_t x, int32_t y)) {
    return CALL(Canvas_SetKeyFromPixel, self->target, x, y);
}
