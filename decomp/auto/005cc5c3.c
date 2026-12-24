#include "../decomp.h"

/* fgetc-like byte reader with buffered counter; refills via Filbuf when counter goes negative */
GAME_FN(0x5cc5c3, CDECLCALL, uint32_t, Stream_GetByte_5cc5c3, (uint32_t *fp)) {
    uint32_t count = FIELD(uint32_t, fp, 0x04) - 1;
    FIELD(uint32_t, fp, 0x04) = count;
    if (count & 0x80000000u) {
        return CALL_CDECL(0x5cb615, fp);
    }
    uint32_t p = FIELD(uint32_t, fp, 0x00);
    uint32_t b = *(uint8_t *)p;
    FIELD(uint32_t, fp, 0x00) = p + 1;
    return b;
}
