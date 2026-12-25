#include "../decomp.h"

/* moves each of the 3 bytes one step toward the source, through a table indexed by src - 2*self */
GAME_FN(0x4d1f10, THISCALL, uint8_t *, Pixel24_StepTowards, (uint8_t *self, uint8_t *src, uint32_t unused)) {
    uint32_t old0 = self[0];
    uint32_t goal0 = src[0];
    uint8_t step0 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal0 - old0 * 2));
    uint32_t old1 = self[1];
    self[0] = (uint8_t)(step0 + old0);
    uint32_t goal1 = src[1];
    uint8_t step1 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal1 - old1 * 2));
    uint32_t old2 = self[2];
    self[1] = (uint8_t)(step1 + old1);
    uint32_t goal2 = src[2];
    uint8_t step2 = *(uint8_t *)(uintptr_t)(ADDR(Pixel_DiffTable) + (goal2 - old2 * 2));
    self[2] = (uint8_t)(step2 + old2);
    (void)unused;
    return self;
}
