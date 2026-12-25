#include "../decomp.h"

static void div_u64_u32(uint32_t nHi, uint32_t nLo, uint32_t d, uint32_t *qHi, uint32_t *qLo)
{
    uint32_t rem = 0;
    uint32_t hi = 0;
    uint32_t lo = 0;
    int i;

    for (i = 63; i >= 0; --i) {
        uint32_t bit;
        uint32_t shifted;
        uint32_t carry;
        uint32_t qbit = 0;

        if (i >= 32) {
            bit = (nHi >> (i - 32)) & 1u;
        } else {
            bit = (nLo >> i) & 1u;
        }

        carry = rem >> 31;
        shifted = (rem << 1) | bit;

        if (carry != 0u || shifted >= d) {
            shifted -= d;
            qbit = 1u;
        }

        rem = shifted;
        hi = (hi << 1) | (lo >> 31);
        lo = (lo << 1) | qbit;
    }

    *qHi = hi;
    *qLo = lo;
}

/* Computes (param * 1000) / divisor, where divisor comes from the adjusted this object. */
GAME_FN(0x492470, THISCALL, uint64_t, PcmReader_BytesToMs, (uint32_t self, uint32_t param))
{
    uint32_t adjusted;
    uint32_t obj;
    uint32_t divisor;
    uint32_t a;
    uint32_t b;
    uint32_t nHi;
    uint32_t nLo;
    uint32_t qHi;
    uint32_t qLo;

    adjusted = self - *(const uint32_t *)(self - 4);
    obj = *(const uint32_t *)(adjusted - 0x10);
    divisor = *(const uint32_t *)(obj + 8);

    a = (param & 0xFFFFu) * 1000u;
    b = (param >> 16) * 1000u;
    nLo = a + ((b & 0xFFFFu) << 16);
    nHi = (b >> 16) + (nLo < a ? 1u : 0u);

    div_u64_u32(nHi, nLo, divisor, &qHi, &qLo);
    return ((uint64_t)qHi << 32) | (uint64_t)qLo;
}
