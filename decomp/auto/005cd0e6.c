#include "../decomp.h"

/* shifts a 3-dword little-endian value right by a signed bit count */
GAME_FN(0x5cd0e6, CDECLCALL, uint32_t, Mantissa_ShiftRight, (uint32_t *param_1, int32_t param_2)) {
    int32_t q = param_2 / 32;
    int32_t rem = param_2 % 32;
    uint32_t shift1 = (uint32_t)rem & 31u;
    uint32_t shift2 = (uint32_t)(32 - rem) & 31u;
    uint32_t mask = ~(0xffffffffu << shift1);
    uint32_t carry = 0;
    uint32_t *p = param_1;
    int32_t n = 3;

    do {
        uint32_t v = *p;
        uint32_t low = v & mask;
        *p = (v >> shift1) | carry;
        carry = low << shift2;
        ++p;
    } while (--n != 0);

    uint32_t q4 = (uint32_t)q << 2;
    char *base = (char *)param_1;
    uint32_t baseAddr = (uint32_t)param_1;
    int32_t i = 2;
    uint32_t result = 0;

    for (int32_t off = 8; off >= 0; off -= 4) {
        if (i < q) {
            *(uint32_t *)(base + (uint32_t)off) = 0;
            result = baseAddr;
        } else {
            uint32_t v = *(uint32_t *)(base + ((uint32_t)off - q4));
            *(uint32_t *)(base + (uint32_t)off) = v;
            result = v;
        }
        --i;
    }

    return result;
}
