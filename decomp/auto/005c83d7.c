#include "../decomp.h"

/* putc helper for printf output: writes one char to a FILE-like stream and counts it, or sets *count to -1 on error */
GAME_FN(0x5c83d7, CDECLCALL, void, Stream_PutCharCount, (uint32_t ch, int32_t *stream, int32_t *count)) {
    uint32_t result;
    stream[1]--;
    if (stream[1] < 0) {
        result = CALL(CRT_Fputc, ch, stream);
    } else {
        *(uint8_t *)stream[0] = (uint8_t)ch;
        stream[0]++;
        result = (uint8_t)ch;
    }
    if (result == 0xffffffff) {
        *count = -1;
        return;
    }
    (*count)++;
}
