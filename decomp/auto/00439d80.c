#include "../decomp.h"

/* unpacks count 9-bit values (8 of them share 9 bytes) and gives each to Codec_ModPow16 */
GAME_FN(0x439d80, THISCALL, uint32_t, Codec_Unpack9Bit, (void *self, const uint8_t *from, uint32_t count, uint8_t *to, uint32_t exp, uint32_t mod)) {
    uint16_t group;

    for (group = 0; group * 8 < (int32_t)(count & 0xffff); group++) {
        int32_t n = (count & 0xffff) - group * 8;
        for (int i = 0; i < (n > 8 ? 8 : n); i++) {
            const uint8_t *p = from + group * 9 + i;
            uint32_t bits = ((p[1] << 8 | p[0]) & (0x1ff << i)) >> i;
            *to++ = (uint8_t)CALL_THIS(AT_Codec_ModPow16, self, bits, exp, mod);
        }
    }
    return group;
}
