#include "../decomp.h"

/* forwards two output parameters to the object referenced at this+0x8 */
GAME_FN(0x45b120, THISCALL, uint32_t, Holder_GetSize, (void *self, uint32_t *out_a, uint32_t *out_b)) {
    return CALL(Canvas_GetSize, FIELD(void *, self, 0x8), out_a, out_b);
}
