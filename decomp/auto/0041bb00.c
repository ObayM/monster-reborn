#include "../decomp.h"

/* The color as hex text with red and blue swapped, for HTML. */
GAME_FN(0x41bb00, CDECLCALL, uint32_t, Color_FormatHex, (uint32_t v)) {
    uint32_t r = (((v & 0xff) << 8) | ((v >> 8) & 0xff)) << 8;
    r |= (v >> 16) & 0xff;
    WIN32_CDECL(wsprintfA, 0x5f2fe4, STR(0x5eb924, "%x"), r);
    return 0x5f2fe4;
}
