#include "../pixels.h"

/* The color as hex text with red and blue swapped, for HTML. */
GAME_FN(0x41bb00, CDECLCALL, uint32_t, Color_FormatHex, (uint32_t color)) {
    uint32_t rgb = (((color & 0xff) << 8) | ((color >> 8) & 0xff)) << 8;
    rgb |= (color >> 16) & 0xff;
    WIN32_CDECL(wsprintfA, ADDR(Color_HexText), STR(0x5eb924, "%x"), rgb);
    return ADDR(Color_HexText);
}
