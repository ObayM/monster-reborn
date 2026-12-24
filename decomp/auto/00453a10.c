#include "../decomp.h"

/* initializes the object: calls base setup, then fills fields from the argument slots */
GAME_FN(0x453a10, THISCALL, void *, sub_453a10, (void *self, uint32_t a, uint32_t b, uint32_t c)) {
    CALL_THIS(0x45cf80, self, 2);

    FIELD(uint32_t, self, 0x14) = b;
    FIELD(uint32_t, self, 0x18) = c;
    FIELD(uint32_t, self, 0x0c) = c;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x1c) = a;
    FIELD(uint32_t, self, 0x00) = 0x5db3a4u;

    return self;
}
