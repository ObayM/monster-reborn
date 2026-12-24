#include "../decomp.h"

/* initializes the object: calls base setup, then fills fields from the argument slots */
GAME_FN(0x453a10, THISCALL, void *, sub_453a10, (void *self, uint32_t a, uint32_t b, uint32_t c)) {
    uint32_t v14;
    uint32_t v1c;
    uint32_t v0c;

    CALL_THIS(0x45cf80, self, 2);

    v14 = ORIG_STACK(uint32_t, 0x0c);
    v1c = ORIG_STACK(uint32_t, 0x08);
    FIELD(uint32_t, self, 0x14) = v14;

    v0c = ORIG_STACK(uint32_t, 0x10);
    FIELD(uint32_t, self, 0x18) = v0c;
    FIELD(uint32_t, self, 0x0c) = v0c;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x1c) = v1c;
    FIELD(uint32_t, self, 0x00) = 0x5db3a4u;

    return self;
}
