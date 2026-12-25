#include "../decomp.h"

/* returns 1 if flag at +0x10 is set and the signed value at +0x14 is below 0x180 */
GAME_FN(0x487790, THISCALL, uint32_t, FusionMark_IsBusy, (void *self)) {
    if (FIELD(uint8_t, self, 0x10) != 0 && FIELD(int32_t, self, 0x14) < 0x180) {
        return 1;
    }
    return 0;
}
