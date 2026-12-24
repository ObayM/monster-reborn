#include "../decomp.h"

/* computes the converted output size of an audio block through the ACM stream */
GAME_FN(0x4918b0, THISCALL, uint32_t, Acm_CalcStreamOutputSize_4918b0, (void *self, uint32_t blockCount)) {
    uint32_t adjusted = (uint32_t)self - *(uint32_t *)((uint8_t *)self - 4);
    uint8_t *base = (uint8_t *)adjusted;
    uint8_t *frame = (uint8_t *)guest_frame();

    *(volatile uint32_t *)(frame - 4) = adjusted;

    uint32_t samples = (uint32_t)*(uint16_t *)(base - 0x2c);
    uint32_t factor = *(uint32_t *)(base - 0x34);
    uint32_t stream = *(uint32_t *)(base - 0x24);
    uint32_t inputSize = samples * factor * blockCount;

    uint32_t result = CALL_STD(0x5cff00, stream, inputSize, (uint32_t *)(frame + 4), 1);
    if (result != 0) {
        return 0;
    }

    uint32_t estimated = *(volatile uint32_t *)(frame + 4);
    result = CALL_STD(0x5cff00, stream, estimated, (uint32_t *)(frame - 4), 0);
    uint32_t outputSize = *(volatile uint32_t *)(frame - 4);
    return (result == 0) ? outputSize : 0;
}
