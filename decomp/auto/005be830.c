#include "../decomp.h"

/* updates a word table indexed by the low 16 bits of the argument */
GAME_FN(0x5be830, CDECLCALL, uint32_t, sub_5be830, (uint32_t param)) {
    uint16_t *table = &GAME_VAR(uint16_t, 0xa53ccc);
    uint32_t r = CALL_CDECL(0x5be820, param);
    uint32_t idx = param & 0xffff;
    uint16_t w = table[idx];
    uint32_t eax = (r & 0xffff0000u) | w;

    if ((w & 0xff) != 0xff) {
        uint32_t edx = (uint32_t)w + 1;
        edx ^= (w & 0xff);
        edx &= 0xff;
        edx ^= w;
        table[idx] = (uint16_t)edx;
        GAME_VAR(uint16_t, 0xa53cca) = (uint16_t)(GAME_VAR(uint16_t, 0xa53cca) + 1);
    }
    return eax;
}
