#include "../decomp.h"

GAME_FN(0x5b5830, CDECLCALL, uint32_t, Cpu_WantsShieldAndSword, (uint32_t arg))
{
    int32_t slot0, slot4, slot8;
    int32_t x1, y1, m, x2, y2;
    uint32_t bit1, bit2;
    uint8_t *obj = (uint8_t *)(uintptr_t)arg;

    bit1 = obj[2] & 1;
    CALL(Field_GetBestStats, 1u - bit1, &arg, &slot0, 1);
    bit2 = obj[2] & 1;
    CALL(Field_GetBestStats, bit2, &slot4, &slot8, 1);

    x1 = (int32_t)arg;
    y1 = slot0;
    m = (x1 > y1) ? x1 : y1;
    x2 = slot4;
    if (x2 > m) {
        return 0;
    }
    m = (x1 > y1) ? x1 : y1;
    y2 = slot8;
    return (y2 > m) ? 1u : 0u;
}
