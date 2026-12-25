#include "../decomp.h"

/* fills 0x9c0 bytes at this+4 from a raw or container-backed byte source, then finalizes at this+0x9c4 */
GAME_FN(0x40f180, THISCALL, uint32_t, sub_40f180, (uint8_t *self, uint8_t *src)) {
    uint32_t out_addr = (uint32_t)(uintptr_t)self + 4u;
    uint32_t remaining = 0x270u;

    do {
        if (FIELD(uint8_t, src, 0x14) == 0) {
            for (uint32_t i = 0; i < 4; ++i) {
                uint32_t idx = FIELD(uint32_t, src, 0x18);
                FIELD(uint32_t, src, 0x18) = idx + 1u;
                uint32_t addr = FIELD(uint32_t, src, 0x8) + idx;
                uint8_t b = *(uint8_t *)(uintptr_t)addr;
                *(uint8_t *)(uintptr_t)(out_addr + i) = b;
            }
        } else {
            for (int32_t i = 0; i < 4; ++i) {
                uint32_t pos = FIELD(uint32_t, src, 0xc);
                CALL(Vector_InsertN_45bc20, (uint8_t *)src + 4, pos, 1u,
                          (uint8_t *)(uintptr_t)(out_addr + (uint32_t)i));
            }
        }
        out_addr += 4u;
        remaining -= 1u;
    } while (remaining != 0);

    return CALL(Buffer_Read4_55d910, (uint8_t *)src,
                     (uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)self + 0x9c4u));
}
