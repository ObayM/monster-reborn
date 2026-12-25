#include "../decomp.h"

/* calls an init helper, then runs a second helper on this+4 (0x300) and this+8 (0x500); returns 0 */
GAME_FN(0x4a6480, THISCALL, uint32_t, sub_4a6480, (void *self)) {
    CALL(Owner_ReleaseChildren, self);
    CALL(DInput_Create, self, (uint32_t)((char *)self + 4), 0x300);
    CALL(DInput_Create, self, (uint32_t)((char *)self + 8), 0x500);
    return 0;
}
