#include "../decomp.h"

/* increments the low byte of the 16-bit table entry indexed by param & 0xffff */
GAME_FN(0x5be830, CDECLCALL, uint32_t, sub_5be830, (uint32_t param)) {
    uint16_t *table = &GAME_VAR(uint16_t, 0xa53ccc);
    uint32_t idx;
    uint16_t w;

    (void)CALL_CDECL(0x5be820, param);

    idx = param & 0xffff;
    w = table[idx];

    if ((w & 0xff) != 0xff) {
        uint32_t delta = (uint32_t)w + 1;
        delta ^= (w & 0xff);
        delta &= 0xff;
        delta ^= (uint32_t)w;
        table[idx] = (uint16_t)delta;
        GAME_VAR(uint16_t, 0xa53cca) = (uint16_t)(GAME_VAR(uint16_t, 0xa53cca) + 1);
    }

    return (uint32_t)w;
}
