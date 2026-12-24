#include "../decomp.h"

/* counts the number of trailing zero bits in a 32-bit value */
GAME_FN(0x47a040, STDCALL, int32_t, CountTrailingZeros_47a040, (uint32_t value)) {
    int32_t iVar1 = 0;
    int32_t v = (int32_t)value;
    while ((v & 1) == 0) {
        v = v >> 1;
        iVar1 = iVar1 + 1;
    }
    return iVar1;
}
