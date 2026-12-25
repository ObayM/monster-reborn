#include "../decomp.h"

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
