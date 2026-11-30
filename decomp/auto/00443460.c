#include "../decomp.h"

/* constructor for a singleton-style object (stores itself in global 0x5f3234) */
GAME_FN(0x443460, THISCALL, uint32_t *, sub_443460_443460, (uint32_t *self)) {
    uint8_t local_11 = 0;
    uint32_t *node;
    uint32_t r;

    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x08) = 0x5daf34;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = local_11;
    node = (uint32_t *)CALL_CDECL(0x54a1d0, 0x20);
    node[0] = (uint32_t)node;
    node[1] = (uint32_t)node;
    FIELD(uint32_t, self, 0x1c) = (uint32_t)node;
    FIELD(uint32_t, self, 0x20) = 0;
    CALL_THIS(0x496610, (uint8_t *)self + 0x24);
    CALL_STD(0x5c3e67, (uint8_t *)self + 0x50, 0x10, 2, 0x4597b0, 0x55dc70);
    FIELD(uint32_t, self, 0x00) = 0x5daf30;
    GAME_VAR(uint32_t, 0x5f3234) = (uint32_t)self;
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint8_t, self, 0x41) = 0;
    r = CALL_CDECL(0x4955f0);
    if (r != 0) {
        FIELD(uint8_t, self, 0x40) = 0;
        return self;
    }
    FIELD(uint8_t, self, 0x40) = 1;
    return self;
}
