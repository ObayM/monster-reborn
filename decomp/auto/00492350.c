#include "../decomp.h"

/* returns (virtual_method(this-0xc) * 1000) / [[this-0x10]+8] */
GAME_FN(0x492350, THISCALL, uint32_t, PcmReader_GetPositionMs, (uint8_t *self)) {
    uint32_t obj = FIELD(uint32_t, self, -0xc);
    uint32_t vtbl = FIELD(uint32_t, obj, 0);
    uint32_t value = CALL_THIS(FIELD(uint32_t, vtbl, 0x18), obj);
    uint32_t container = FIELD(uint32_t, self, -0x10);
    uint32_t divisor = FIELD(uint32_t, container, 8);
    uint64_t product = (uint64_t)value * 1000u;
    return CALL(Crt_DivideU64, (uint32_t)product, (uint32_t)(product >> 32), divisor, 0u);
}
