#include "../decomp.h"

/* advances a counter while skipping whitespace characters on a stream */
GAME_FN(0x5cc5f4, CDECLCALL, uint32_t, Scan_SkipWhitespace, (uint32_t *count, uint32_t *fp)) {
    uint32_t ch;
    do {
        ++*count;
        ch = CALL(Stream_GetByte, fp);
    } while (CALL(Flags_HasBit8, ch));
    return ch;
}
