#include "../decomp.h"

/* reads 4 bytes: either inserts them from out into a vector, or pulls them from a buffer into out */
GAME_FN(0x55d910, THISCALL, uint32_t, Buffer_Read4_55d910, (uint8_t *self, uint8_t *out)) {
    if (*(volatile uint8_t *)(self + 0x14) != 0) {
        int32_t i = 0;
        do {
            uint32_t pos = *(volatile uint32_t *)(self + 0xc);
            CALL(Vector_InsertN_45bc20, self + 4, pos, 1, (uint32_t)(out + i));
            i++;
        } while (i < 4);
        return (uint32_t)self;
    }

    int32_t i = 0;
    do {
        uint32_t idx = *(volatile uint32_t *)(self + 0x18);
        *(volatile uint32_t *)(self + 0x18) = idx + 1;
        uint32_t buf = *(volatile uint32_t *)(self + 8);
        *(volatile uint8_t *)(out + i) = *(volatile uint8_t *)(uint32_t)(buf + idx);
        i++;
    } while (i < 4);
    return (uint32_t)self;
}
