#include "../decomp.h"

/* initializes a large game object: embedded subobjects, buffers and vtables */
GAME_FN(0x563140, THISCALL, uint8_t *, sub_563140, (uint8_t *self)) {
    uint8_t unknown;

    CALL(sub_562ff0, self + 0xc);
    CALL(sub_562ff0, self + 0x7c);

    unknown = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint32_t, self, 0xf0) = 0;
    FIELD(uint8_t, self, 0xec) = unknown;
    FIELD(uint32_t, self, 0xf4) = 0;
    FIELD(uint32_t, self, 0xf8) = 0;

    CALL(Array_ForEachStride, (uint32_t)(self + 0xfc), 0x10, 0x10, 0x4597b0, AT_Buffer_Free_45b9f0);

    unknown = ORIG_STACK(uint8_t, 0xf);
    FIELD(uint8_t, self, 0x1fc) = unknown;
    FIELD(uint32_t, self, 0x200) = 0;
    FIELD(uint32_t, self, 0x204) = 0;
    FIELD(uint32_t, self, 0x208) = 0;
    FIELD(uint8_t, self, 0x354) = unknown;
    FIELD(uint32_t, self, 0x358) = 0;
    FIELD(uint32_t, self, 0x35c) = 0;
    FIELD(uint32_t, self, 0x360) = 0;
    FIELD(uint8_t, self, 0x364) = unknown;
    FIELD(uint32_t, self, 0x368) = 0;
    FIELD(uint32_t, self, 0x36c) = 0;
    FIELD(uint32_t, self, 0x370) = 0;
    FIELD(uint32_t, self, 0x390) = 0;
    FIELD(uint32_t, self, 0x38c) = 0x5db480u;
    FIELD(uint32_t, self, 0x398) = 0;
    FIELD(uint32_t, self, 0x394) = 0;
    FIELD(uint32_t, self, 0x3a4) = 0;
    FIELD(uint32_t, self, 0x3a0) = 0x5db478u;
    FIELD(uint32_t, self, 0x3ac) = 0;
    FIELD(uint32_t, self, 0x3a8) = 0;
    FIELD(uint32_t, self, 0x3b8) = 0;
    FIELD(uint32_t, self, 0x3b4) = 0x5db470u;
    FIELD(uint32_t, self, 0x3c0) = 0;
    FIELD(uint32_t, self, 0x3bc) = 0;
    FIELD(uint32_t, self, 0x000) = 0x5dcdb4u;
    FIELD(uint8_t, self, 0x20c) = 0;
    FIELD(uint8_t, self, 0x30c) = 1;
    FIELD(uint32_t, self, 0x374) = 0;
    FIELD(uint32_t, self, 0x378) = 0;
    FIELD(uint8_t, self, 0x380) = 0;
    FIELD(uint32_t, self, 0x384) = 0x808080u;
    FIELD(uint32_t, self, 0x388) = 0xffffffffu;
    FIELD(uint32_t, self, 0x39c) = 0;
    for (uint32_t i = 0; i < 0x10; i++) {
        FIELD(uint32_t, self, 0x314 + i * 4) = 0;
    }
    FIELD(uint8_t, self, 0x3b0) = 0;
    return self;
}
