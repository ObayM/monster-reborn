#include "../decomp.h"

/* pushes a byte back onto a stream, unless there is nothing to push back */
GAME_FN(0x5cc5dd, CDECLCALL, void, Stream_PutBackByte, (uint32_t ch, uint32_t *fp)) {
    if (ch != 0xffffffff)
        CALL(Stream_PutChar, ch, fp);
}
