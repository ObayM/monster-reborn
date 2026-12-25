#include "../decomp.h"

/* Calls a virtual method at +0x24 on a nested object, scales the result by 1000, and divides it by this[-0x30]. */
GAME_FN(0x491780, THISCALL, uint32_t, AcmReader_GetDurationMs, (uint8_t *self)) {
    uint32_t outer = FIELD(uint32_t, self, -0x40);
    uint32_t nestedBase = FIELD(uint32_t, (void *)outer, 0x04);
    uint32_t obj = nestedBase + (uint32_t)(uintptr_t)self - 0x40;
    uint32_t vtable = FIELD(uint32_t, (void *)obj, 0x00);
    uint32_t v = CALL_THIS(FIELD(uint32_t, (void *)vtable, 0x24), (void *)obj);

    uint32_t lo = CALL(Crt_Multiply64, v, 0, 1000, 0);

    uint32_t vlow16 = v & 0xFFFFu;
    uint32_t vhigh16 = v >> 16;
    uint32_t a = vlow16 * 1000u;
    uint32_t b = vhigh16 * 1000u;
    uint32_t mid = (a >> 16) + b;
    uint32_t hi = mid >> 16;

    uint32_t divisor = FIELD(uint32_t, self, -0x30);
    return CALL(Crt_DivideU64, lo, hi, divisor, 0);
}
