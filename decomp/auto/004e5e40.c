#include "../decomp.h"

/* blends two RGBA-like byte tuples in place using the 256x256 scaling table */
GAME_FN(0x4e5e40, THISCALL, uint8_t *, Pixel32_Composite, (uint8_t *self, uint8_t *other)) {
    const uint8_t *table = (const uint8_t *)ADDR(Pixel_MulTable);

    uint32_t self3 = self[3];
    uint32_t other3 = other[3];
    uint32_t b = table[(self3 << 8) + 255u - other3];
    uint32_t sum = other3 + b;

    self[3] = (uint8_t)sum;
    if (sum == 0) {
        return self;
    }

    uint32_t offOther = ((other3 * 255u) / sum) << 8;
    uint32_t offB = ((b * 255u) / sum) << 8;

    uint32_t self2 = self[2];
    uint32_t other2 = other[2];
    uint8_t result2 = (uint8_t)(table[offOther + other2] + table[offB + self2]);

    uint32_t self1 = self[1];
    self[2] = result2;

    uint32_t other1 = other[1];
    uint8_t result1 = (uint8_t)(table[offOther + other1] + table[offB + self1]);

    uint32_t self0 = self[0];
    self[1] = result1;

    uint32_t other0 = other[0];
    uint8_t result0 = (uint8_t)(table[offOther + other0] + table[offB + self0]);

    self[3] = 0xff;
    self[0] = result0;
    return self;
}
