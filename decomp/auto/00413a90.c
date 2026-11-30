#include "../decomp.h"

/* sets up the global state struct at 0x5f2fc4 with the given value and resets its fields */
GAME_FN(0x413a90, CDECLCALL, void, sub_413a90, (int32_t value)) {
    uint32_t base = GAME_VAR(uint32_t, 0x5f2fc4);
    FIELD(int32_t, (void *)base, 0x18) = value;
    FIELD(uint32_t, (void *)base, 0x10) = 1;
    FIELD(uint32_t, (void *)base, 0x20) = (value == 0);
    FIELD(uint32_t, (void *)base, 0x14) = 0;
    FIELD(uint32_t, (void *)base, 0x24) = 0xffffffff;
    FIELD(uint32_t, (void *)base, 0x1c) = 0xffffffff;
}
