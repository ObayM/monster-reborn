#include "../decomp.h"

/* zeroes two object fields (dword at 0x28 and byte at 0x30); returns 0 as the original leaves EAX zeroed */
GAME_FN(0x47c550, THISCALL, uint32_t, LifeDisplay_CancelChange, (void *self)) {
    FIELD(uint32_t, self, 0x28) = 0;
    FIELD(uint8_t, self, 0x30) = 0;
    return 0;
}
