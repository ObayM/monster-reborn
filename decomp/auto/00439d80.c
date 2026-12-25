#include "../decomp.h"

/* unpacks count 9-bit values (8 of them share 9 bytes) and gives each to 439c00 */
GAME_FN(0x439d80, THISCALL, uint32_t, Codec_Unpack9Bit, (void *self, const uint8_t *from, uint32_t count, uint8_t *to, uint32_t a, uint32_t b))
{
    uint16_t group;
    for (group = 0; group * 8 < (int)(count & 0xffff); group++) {
        int n = (count & 0xffff) - group * 8;
        for (int i = 0; i < (n > 8 ? 8 : n); i++) {
            const uint8_t *p = from + group * 9 + i;
            *to++ = CALL_THIS(AT_Codec_ModPow16, self, ((p[1] << 8 | p[0]) & 0x1ff << i) >> i, a, b);
        }
    }
    return group;
}
