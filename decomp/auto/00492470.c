#include "../types/audio_reader.h"

/* 64 by 32 bit unsigned division, done bit by bit since the 32-bit build has no instruction for it */
static void div_u64_u32(uint32_t n_hi, uint32_t n_lo, uint32_t divisor, uint32_t *q_hi, uint32_t *q_lo)
{
    uint32_t rem = 0;
    uint32_t hi = 0;
    uint32_t lo = 0;

    for (int i = 63; i >= 0; --i) {
        uint32_t bit = i >= 32 ? (n_hi >> (i - 32)) & 1u : (n_lo >> i) & 1u;
        uint32_t shifted = (rem << 1) | bit;
        uint32_t qbit = 0;

        if ((rem >> 31) != 0 || shifted >= divisor) {
            shifted -= divisor;
            qbit = 1u;
        }

        rem = shifted;
        hi = (hi << 1) | (lo >> 31);
        lo = (lo << 1) | qbit;
    }

    *q_hi = hi;
    *q_lo = lo;
}

/* Turns a byte position into milliseconds: bytes * 1000 / bytes per second. */
GAME_FN(0x492470, THISCALL, uint64_t, PcmReader_BytesToMs, (uint32_t self, uint32_t bytes))
{
    /* this is the reader's virtual base at the end of the object; the vbtable just before it leads back */
    uint32_t reader = self - *(const uint32_t *)(self - 4);
    WaveFormat *format = *(WaveFormat **)((uint8_t *)reader - 0x10);
    uint32_t bytes_per_second = format->bytes_per_second;

    uint32_t low = (bytes & 0xFFFFu) * 1000u;
    uint32_t high = (bytes >> 16) * 1000u;
    uint32_t n_lo = low + ((high & 0xFFFFu) << 16);
    uint32_t n_hi = (high >> 16) + (n_lo < low);

    uint32_t q_hi;
    uint32_t q_lo;
    div_u64_u32(n_hi, n_lo, bytes_per_second, &q_hi, &q_lo);
    return ((uint64_t)q_hi << 32) | (uint64_t)q_lo;
}
