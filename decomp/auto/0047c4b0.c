#include "../decomp.h"

/* returns 1 unless the count is >= 0x100 and either the flag is set or no buffer is present */
GAME_FN(0x47c4b0, THISCALL, uint32_t, LifeDisplay_IsBusy, (uint8_t *self)) {
    if ((int32_t)FIELD(int32_t, self, 0x34) >= 0x100 &&
        (FIELD(uint8_t, self, 0x30) != 0 || FIELD(uint32_t, self, 0x28) == 0)) {
        return 0;
    }
    return 1;
}
