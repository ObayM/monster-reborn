#include "../decomp.h"

/* Destroys the object's owned arrays, subobjects and string references, then resets its vtable and base state. */
GAME_FN(0x440020, THISCALL, uint32_t, Object_Cleanup_440020, (uint8_t *self)) {
    uint8_t *it = (uint8_t *)FIELD(uint32_t, self, 0xf8);
    uint8_t *end = (uint8_t *)FIELD(uint32_t, self, 0xfc);

    while (it != end) {
        uint32_t *vtbl = (uint32_t *)FIELD(uint32_t, it, 0);
        CALL_THIS(vtbl[0], (void *)it, 0);
        it += 0x10;
    }

    CALL_CDECL(0x54a2d0, FIELD(uint32_t, self, 0xf8));
    FIELD(uint32_t, self, 0xf8) = 0;
    FIELD(uint32_t, self, 0xfc) = 0;
    FIELD(uint32_t, self, 0x100) = 0;

    CALL_THIS(0x402850, (void *)(self + 0xd8), 1);

    FIELD(uint32_t, self, 0x5c) = 0x5da4b0;
    CALL_THIS(GAME_VAR(uint32_t, 0x5da4c4), (void *)(self + 0x5c), 0x7fffffff);

    CALL_THIS(0x41cdc0, (void *)(self + 0xb8));
    CALL_THIS(0x41cd70, (void *)(self + 0xb8));
    CALL_THIS(0x549630, (void *)(self + 0x5c));

    FIELD(uint32_t, self, 0x4c) = 0x5da9f0;
    CALL_THIS(0x443050, (void *)(self + 0x4c));
    FIELD(uint32_t, self, 0x4c) = 0x5da448;
    FIELD(uint32_t, self, 0x48) = 0x5da8dc;

    {
        uint32_t p = FIELD(uint32_t, self, 0x38);
        if (p != 0) {
            uint8_t c = *(uint8_t *)(p - 1);
            if (c == 0 || c == 0xff) {
                CALL_CDECL(0x54a2d0, p - 1);
            } else {
                *(uint8_t *)(p - 1) = (uint8_t)(c - 1);
            }
        }
    }

    FIELD(uint32_t, self, 0x38) = 0;
    FIELD(uint32_t, self, 0x3c) = 0;
    FIELD(uint32_t, self, 0x40) = 0;

    FIELD(uint32_t, self, 0x00) = 0x5dac44;
    return CALL_THIS(0x45cfe0, self);
}
