#include "../decomp.h"

/* computes (interface value * 1000) / field_0x20 and keeps the low 32 bits */
GAME_FN(0x55ed40, THISCALL, uint32_t, Sound_GetProgress, (void *self)) {
    uint32_t obj = FIELD(uint32_t, self, 0x04);
    if (obj == 0) return 0xffffffffu;

    uint32_t divisor = FIELD(uint32_t, self, 0x20);
    if (divisor == 0) return 0xffffffffu;

    uint32_t out[2];
    uint32_t vtable = FIELD(uint32_t, (void *)(uintptr_t)obj, 0x00);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtable, 0x10);

    if (CALL_STD(fn, obj, &out[0], &out[1]) != 0) {
        return 0xffffffffu;
    }

    uint64_t product = (uint64_t)out[0] * 1000u;
    return (uint32_t)(product / (uint64_t)divisor);
}
