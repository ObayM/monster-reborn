#include "../decomp.h"

/* Posts two encoded events derived from the 16-bit value at p+2. */
GAME_FN(0x585310, CDECLCALL, uint64_t, Event_PostEncodedPair_585310, (const uint8_t *p)) {
    uint32_t w = (uint32_t)*(const uint16_t *)(p + 2);

    uint32_t a1 = (w << 15) | 0x94u;
    uint32_t a2 = (w >> 1) & 0x1fu;
    uint64_t r1 = CALL_CDECL64(0x5b9170, a1, a2, 0u, 0u);

    uint32_t r1_edx = (uint32_t)(r1 >> 32);
    uint32_t b1 = (r1_edx & 0xffff0000u) | ((w & 1u) << 15) | 0x3au;
    uint64_t r2 = CALL_CDECL64(0x5b9170, b1, 0u, 0u, 0u);

    return r2 & 0xffffffffffff0000ULL;
}
