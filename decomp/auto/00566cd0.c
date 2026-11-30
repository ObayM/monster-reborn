#include "../decomp.h"

/* sets a pair of ints at +0x30/+0x34 and flags dirty at +0x67 if changed */
GAME_FN(0x566cd0, THISCALL, void, SetPairDirty_566cd0, (void *self, int32_t a, int32_t b)) {
    if (FIELD(int32_t, self, 0x30) != a || FIELD(int32_t, self, 0x34) != b) {
        FIELD(int32_t, self, 0x30) = a;
        FIELD(int32_t, self, 0x34) = b;
        FIELD(uint8_t, self, 0x67) = 1;
    }
}
