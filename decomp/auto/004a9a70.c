#include "../decomp.h"

/* constructor zeroing fields and setting vtable 0x5dc6e8 */
GAME_FN(0x4a9a70, THISCALL, void *, sub_4a9a70, (void *self)) {
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint32_t, self, 0x08) = 0;
    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x00) = 0x5dc6e8;
    return self;
}
