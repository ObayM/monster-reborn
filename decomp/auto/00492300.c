#include "../decomp.h"

/* returns (virtual call result at vtbl+0x24 of the virtual-base subobject) * 1000 / (*(this[-0x10] + 8)) */
GAME_FN(0x492300, THISCALL, uint32_t, PcmReader_GetDurationMs, (uint8_t *self)) {
    uint8_t *vb = FIELD(uint8_t *, self, -0x14);
    int32_t off = FIELD(int32_t, vb, 4);
    uint8_t *obj = self + off - 0x14;
    uint32_t v = CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, obj, 0), 0x24), obj);
    uint8_t *other = FIELD(uint8_t *, self, -0x10);
    uint32_t d = FIELD(uint32_t, other, 8);
    uint64_t p = (uint64_t)v * 1000u;
    return (uint32_t)(p / d);
}
