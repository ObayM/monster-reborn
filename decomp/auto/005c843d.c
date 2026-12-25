#include "../decomp.h"

/* loops over a char buffer, feeding each char to a per-char output routine until the error flag becomes -1 */
GAME_FN(0x5c843d, CDECLCALL, void, Stream_PutChars, (const char *buf, int count, uint32_t arg, int32_t *state)) {
    while (count > 0) {
        count--;
        int32_t c = (int8_t)*buf;
        buf++;
        CALL(Stream_PutCharCount, c, arg, state);
        if (*state == -1) {
            return;
        }
    }
}
