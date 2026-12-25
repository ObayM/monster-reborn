#include "../decomp.h"

/* writes one char `times` times, stopping as soon as the count goes to -1 */
GAME_FN(0x5c840c, CDECLCALL, void, Stream_PutCharRepeat, (uint32_t ch, int32_t times, uint32_t stream, int32_t *count)) {
    while (times > 0) {
        times--;
        CALL(Stream_PutCharCount, ch, stream, count);
        if (*count == -1) return;
    }
}
