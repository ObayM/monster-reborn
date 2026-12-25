#include "../decomp.h"

/* returns 1 unless offset 0x14 == 0x100 and offset 0x18 == 0 */
GAME_FN(0x4188b0, THISCALL, uint32_t, CardView_IsMoving, (void *self)) {
    if (FIELD(uint32_t, self, 0x14) == 0x100 && FIELD(uint32_t, self, 0x18) == 0)
        return 0;
    return 1;
}
