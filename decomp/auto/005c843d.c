#include "../decomp.h"

/* feeds each char of a buffer to the putc helper, stopping as soon as the count goes to -1 */
GAME_FN(0x5c843d, CDECLCALL, void, Stream_PutChars, (const char *text, int32_t length, uint32_t stream, int32_t *count)) {
    while (length > 0) {
        length--;
        int32_t ch = (int8_t)*text++;
        CALL(Stream_PutCharCount, ch, stream, count);
        if (*count == -1) return;
    }
}
