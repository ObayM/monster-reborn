#include "../decomp.h"

/* initializes a list link object to point to itself or be empty depending on a flag */
GAME_FN(0x55cd10, THISCALL, uint32_t, SceneRef_Construct, (void *self, uint32_t param_1, uint32_t param_2)) {
    FIELD(uint32_t, self, 0x4) = param_1;
    FIELD(uint32_t, self, 0x0) = ADDR(SceneRef_Vtable);
    if ((param_2 & 0xff) != 0) {
        FIELD(uint32_t, self, 0xc) = (uint32_t)(uintptr_t)self;
        FIELD(uint32_t, self, 0x8) = (uint32_t)(uintptr_t)self;
    } else {
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, self, 0x8) = 0;
    }
    return (uint32_t)(uintptr_t)self;
}
