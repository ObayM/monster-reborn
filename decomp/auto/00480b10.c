#include "../decomp.h"

/* returns whether the 32-bit field at 0xa0 is not -1 (i.e. valid/assigned) */
GAME_FN(0x480b10, THISCALL, uint32_t, PhaseName_IsShown, (void *self)) {
    return FIELD(int32_t, self, 0xa0) != -1;
}
