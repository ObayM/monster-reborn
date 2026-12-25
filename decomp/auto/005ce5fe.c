#include "../decomp.h"

/* checks flag tables for a character index: byte flag mask or word flag mask */
GAME_FN(0x5ce5fe, CDECLCALL, uint32_t, Char_TestTables, (uint32_t a, uint32_t mask, uint32_t b)) {
    uint32_t idx = a & 0xff;
    uint8_t m = (uint8_t)b;
    if ((GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + idx) & m) != 0)
        return 1;
    if (mask != 0) {
        if ((GAME_VAR(uint16_t, 0x5f0ff2 + idx * 2) & mask) != 0)
            return 1;
    }
    return 0;
}
