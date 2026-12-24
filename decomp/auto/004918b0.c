#include "../decomp.h"

/* computes the converted output size of an audio block through the ACM stream */
GAME_FN(0x4918b0, THISCALL, uint32_t, Acm_CalcStreamOutputSize_4918b0, (uint8_t *self, uint32_t size)) {
    uint32_t out;
    self -= FIELD(uint32_t, self, -4);
    uint32_t stream = FIELD(uint32_t, self, -0x24);
    if (CALL_STD(0x5cff00, stream, FIELD(uint16_t, self, -0x2c) * FIELD(uint32_t, self, -0x34) * size, &size, 1) != 0) return 0;
    if (CALL_STD(0x5cff00, FIELD(uint32_t, self, -0x24), size, &out, 0) != 0) return 0;
    return out;
}
