#include "../decomp.h"

/* Computes (virtual call result * 1000) / divisor using 64-bit intermediate arithmetic. */
GAME_FN(0x4917d0, THISCALL, uint32_t, AcmReader_GetPositionMs, (uint8_t *self)) {
    uint32_t *obj = (uint32_t *)FIELD(uint32_t, self, -0xc);
    uint32_t *vtable = (uint32_t *)FIELD(uint32_t, obj, 0);
    uint32_t value = CALL_THIS(FIELD(uint32_t, vtable, 0x18), obj);

    uint32_t *holder = (uint32_t *)FIELD(uint32_t, self, -0x3c);
    uint32_t divisor = FIELD(uint32_t, holder, 8);

    uint32_t low = CALL(Crt_Multiply64, value, 0, 0x3e8, 0);
    uint32_t high = (uint32_t)(((uint64_t)value * 0x3e8u) >> 32);

    return CALL(Crt_DivideU64, low, high, divisor, 0);
}
