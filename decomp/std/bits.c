/* Count of set bits */
#include "../decomp.h"

/* population count (number of set bits) of a 32-bit value */
GAME_FN(0x43b9d0, CDECLCALL, uint32_t, Bits_Count, (uint32_t x)) {
    uint32_t u;
    u = (x >> 1 & 0x55555555) + (x & 0x55555555);
    u = (u >> 2 & 0x33333333) + (u & 0x33333333);
    u = (u >> 4 & 0x0f0f0f0f) + (u & 0x0f0f0f0f);
    u = (u >> 8 & 0x00ff00ff) + (u & 0x00ff00ff);
    return (u >> 16) + (u & 0xffff);
}

/* counts the number of trailing zero bits in a 32-bit value */
GAME_FN(0x47a040, STDCALL, int32_t, Bit_CountTrailingZeros, (uint32_t value)) {
    int32_t bits = (int32_t)value;
    int32_t count = 0;
    while ((bits & 1) == 0) {
        bits = bits >> 1;
        count++;
    }
    return count;
}
