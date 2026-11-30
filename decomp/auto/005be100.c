#include "../decomp.h"

/* writes a marker word, then stores the 16-bit two's-complement checksum of the 0x8c2-word block at 0xa53cc0 */
GAME_FN(0x5be100, CDECLCALL, uint32_t, Checksum_Fix_5be100, (void)) {
    uint16_t *p = (uint16_t *)0xa53cc0;
    uint16_t sum = 0;
    int n = 0x8c2;
    GAME_VAR(uint16_t, 0xa54e42) = 0xfba5;
    do {
        sum = (uint16_t)(sum + *p);
        p++;
        n--;
    } while (n != 0);
    GAME_VAR(uint16_t, 0xa54e44) = (uint16_t)(~sum + 1);
    return (uint32_t)(uintptr_t)p;
}
