#include "../decomp.h"

/* putc-style helper used by printf output: writes one char to a FILE-like stream, counts chars, or sets -1 on error */
GAME_FN(0x5c83d7, CDECLCALL, void, Stream_PutCharCount_5c83d7, (uint32_t ch, int32_t *stream, int32_t *count)) {
    uint32_t r;
    stream[1]--;
    if (stream[1] < 0) {
        r = CALL_CDECL(0x5c7b7e, ch, stream);
    } else {
        uint8_t c = (uint8_t)ch;
        *(uint8_t *)stream[0] = c;
        stream[0]++;
        r = c;
    }
    if (r == 0xffffffff) {
        *count = -1;
        return;
    }
    (*count)++;
}
