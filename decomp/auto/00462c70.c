#include "../decomp.h"

/* initializes 9-element array of 0x18-byte objects at self, then zeroes fields 0xd8..0xe0 */
GAME_FN(0x462c70, THISCALL, void *, sub_462c70, (void *self)) {
    ORIG_STACK(uint32_t, 0) = 0x44c710;
    ORIG_STACK(uint32_t, 4) = 0x4941c0;
    CALL_STD(0x5c3e67, self, 0x18, 9);
    ORIG_STACK(uint32_t, -16) = 0x462c82;
    FIELD(uint32_t, self, 0xdc) = 0;
    FIELD(uint32_t, self, 0xe0) = 0;
    FIELD(uint32_t, self, 0xd8) = 0;
    return self;
}
