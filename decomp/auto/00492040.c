#include "../decomp.h"

/* unsigned 64-bit quotient of ((param_2 * 1000) / dword at (adjusted this - 0x30)) */
GAME_FN(0x492040, THISCALL, uint64_t, DShowReader_BytesToMs, (void *self, uint32_t param_2)) {
    uint32_t adj = (uint32_t)(uintptr_t)self - *(uint32_t *)((uint8_t *)self - 4);
    uint32_t p = param_2;

    uint32_t prod_lo = CALL(Crt_Multiply64, p, 0u, 1000u, 0u);
    uint64_t full_prod = (uint64_t)p * 1000u;
    uint64_t prod = (full_prod & 0xffffffff00000000ULL) | (uint64_t)prod_lo;

    uint32_t divisor = *(uint32_t *)(uintptr_t)(adj - 0x30);
    uint32_t quot_lo = CALL(Crt_DivideU64, (uint32_t)prod, (uint32_t)(prod >> 32), divisor, 0u);

    uint64_t quot = prod / (uint64_t)divisor;
    return (quot & 0xffffffff00000000ULL) | (uint64_t)quot_lo;
}
