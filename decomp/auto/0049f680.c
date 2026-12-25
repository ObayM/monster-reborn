#include "../decomp.h"

/* builds an 8-dword block from a 4-dword source (defaulting via 0x496c00) and forwards it to DrawQuad_49f760 */
GAME_FN(0x49f680, THISCALL, uint32_t, sub_49f680, (void *self, uint8_t *p1, uint32_t *src, uint32_t p3, uint32_t p4)) {
    uint32_t block[8];

    if (src == NULL) {
        src = (uint32_t *)CALL(sub_496c00, *(uint32_t *)(p1 + 8));
    }
    block[0] = src[0];
    block[1] = src[1];
    block[2] = src[2];
    block[3] = src[1];
    block[4] = src[0];
    block[5] = src[3];
    block[6] = src[2];
    block[7] = src[3];
    return CALL(DrawQuad_49f760, self, p1, block, p3, p4, 0);
}
