#include "../decomp.h"

/* reads the next byte from a FILE, refilling the buffer when it runs out */
GAME_FN(0x5cc5c3, CDECLCALL, uint32_t, Stream_GetByte, (uint32_t *fp)) {
    uint32_t count = FIELD(uint32_t, fp, 0x04) - 1;
    FIELD(uint32_t, fp, 0x04) = count;
    if ((int32_t)count < 0)
        return CALL(Crt_Filbuf, fp);

    uint32_t p = FIELD(uint32_t, fp, 0x00);
    uint32_t b = *(uint8_t *)p;
    FIELD(uint32_t, fp, 0x00) = p + 1;
    return b;
}
