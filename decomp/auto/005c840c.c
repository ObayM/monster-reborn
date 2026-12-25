#include "../decomp.h"

/* repeatedly calls sub_5c83d7(a, c, p4) up to n times, stopping early once *p4 == -1 */
GAME_FN(0x5c840c, CDECLCALL, void, Stream_PutCharRepeat, (uint32_t a, int32_t n, uint32_t c, int32_t *p4)) {
    while (n > 0) {
        n--;
        CALL(Stream_PutCharCount, a, c, p4);
        if (*p4 == -1) {
            return;
        }
    }
}
