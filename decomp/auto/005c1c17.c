#include "../decomp.h"

/* constructor: copies a byte field and string data from the argument and installs the vtable */
GAME_FN(0x5c1c17, THISCALL, uint32_t, Ctor_5c1c17, (uint32_t self, uint32_t arg)) {
    CALL_THIS(0x5c6002, self, arg);

    FIELD(uint8_t, self, 0x0c) = FIELD(uint8_t, arg, 0x0c);

    CALL_THIS(0x402850, self + 0x0c, 0);
    CALL_THIS(0x403f40, self + 0x0c, arg + 0x0c, 0, GAME_VAR(uint32_t, 0x5da354));

    FIELD(uint32_t, self, 0x00) = 0x5ddc64;
    return self;
}
