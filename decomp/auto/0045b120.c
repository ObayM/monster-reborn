#include "../decomp.h"

/* forwards two output parameters to the object referenced at this+0x8 */
GAME_FN(0x45b120, THISCALL, uint32_t, sub_45b120, (void *self, uint32_t *out_a, uint32_t *out_b)) {
    return CALL_THIS(0x4977d0, FIELD(void *, self, 0x8), out_a, out_b);
}
