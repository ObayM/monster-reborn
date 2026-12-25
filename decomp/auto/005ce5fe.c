#include "../decomp.h"

/* checks flag tables for a character index: byte flag mask or word flag mask */
GAME_FN(0x5ce5fe, CDECLCALL, uint32_t, Char_TestTables, (uint32_t ch, uint32_t wordMask, uint32_t byteMask)) {
    uint32_t index = ch & 0xff;
    if ((Codepage_LeadByteFlags[index] & (uint8_t)byteMask) != 0) return 1;
    if (wordMask != 0 && (GAME_VAR(uint16_t, ADDR(Ctype_DefaultWideTable) + index * 2) & wordMask) != 0) return 1;
    return 0;
}
