#include "../decomp.h"

/* formats a byte-swapped 24-bit value from the argument into a global buffer with wsprintfA and returns the buffer */
GAME_FN(0x41bb00, CDECLCALL, uint32_t, sub_41bb00, (uint32_t v)) {
    uint32_t r = (((v & 0xff) << 8) | ((v >> 8) & 0xff)) << 8;
    r |= (v >> 16) & 0xff;
    WIN32_CDECL(wsprintfA, 0x5f2fe4, STR(0x5eb924, "%x"), r);
    return 0x5f2fe4;
}
