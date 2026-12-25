#include "../decomp.h"

/* __multtenpow12: scales the 12-byte long double at out by 10^power, one octal digit of the power at a time */
GAME_FN(0x5cf79f, CDECLCALL, void, Float12_MultiplyPow10, (uint16_t *out, int32_t power, int32_t keep)) {
    uint32_t table = ADDR(Float12_Pow10Positive) - 0x60;   /* 10^(1..7), then 10^(8..56) and so on, 0x54 bytes per octal digit */

    if (power == 0) return;
    if (power < 0) {
        power = (int32_t)(0u - (uint32_t)power);
        table = ADDR(Float12_Pow10Negative) - 0x60;
    }
    if (keep == 0) *out = 0;

    while (power != 0) {
        uint32_t digit = (uint32_t)power & 7;
        table += 0x54;
        power >>= 3;
        if (digit == 0) continue;

        uint32_t factor = table + digit * 12;
        uint8_t copy[12];
        if (GAME_VAR(uint16_t, factor) >= 0x8000) {
            for (int i = 0; i < 12; i++) copy[i] = GAME_VAR(uint8_t, factor + i);
            FIELD(uint32_t, copy, 2) -= 1;
            factor = (uint32_t)(uintptr_t)copy;
        }
        CALL(Float12_Multiply, out, factor);
    }
}
