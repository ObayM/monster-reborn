#include "../decomp.h"

/* constructor for a singleton-style object (stores itself in global 0x5f3234) */
GAME_FN(0x443460, THISCALL, uint32_t *, sub_443460, (uint32_t *self)) {
    uint8_t local_11 = 0;
    uint32_t *node;
    uint32_t r;

    FIELD(uint32_t, self, 0x0c) = 0;
    FIELD(uint32_t, self, 0x08) = STR(0x5daf34, "pCD");
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint8_t, self, 0x18) = local_11;
    node = (uint32_t *)CALL(new_54a1d0, 0x20);
    node[0] = (uint32_t)node;
    node[1] = (uint32_t)node;
    FIELD(uint32_t, self, 0x1c) = (uint32_t)node;
    FIELD(uint32_t, self, 0x20) = 0;
    CALL(Object_Ctor_496610, (uint8_t *)self + 0x24);
    CALL(Array_ForEachStride, (uint8_t *)self + 0x50, 0x10, 2, 0x4597b0, AT_RefStr_Release);
    FIELD(uint32_t, self, 0x00) = STR(0x5daf30, "05D");
    GAME_VAR(uint32_t, 0x5f3234) = (uint32_t)self;
    FIELD(uint32_t, self, 0x04) = 0;
    FIELD(uint8_t, self, 0x41) = 0;
    r = CALL(Com_InitThread);
    if (r != 0) {
        FIELD(uint8_t, self, 0x40) = 0;
        return self;
    }
    FIELD(uint8_t, self, 0x40) = 1;
    return self;
}
