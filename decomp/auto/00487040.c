#include "../decomp.h"

/* true if flag byte at +0x10 is set and the signed counter at +0x14 is below 0xf8 */
GAME_FN(0x487040, THISCALL, uint32_t, TributeMark_IsBusy, (uint8_t *self)) {
    if (FIELD(uint8_t, self, 0x10) != 0 && FIELD(int32_t, self, 0x14) < 0xf8) {
        return 1;
    }
    return 0;
}
