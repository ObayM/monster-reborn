#include "../decomp.h"

/* constructor: sets vtable pointer and clears fields 0x04, 0x18, 0x14 */
GAME_FN(0x4a4bd0, THISCALL, void, Dib_Construct, (void *self)) {
    FIELD(uint32_t, self, 0x00) = ADDR(Dib_Vtable);
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x18) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
}
