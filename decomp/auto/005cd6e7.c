#include "../decomp.h"

/* CRT _getbuf: allocate a 4096-byte buffer for a FILE, falling back to its 2-byte internal buffer */
GAME_FN(0x5cd6e7, CDECLCALL, void, CRT_GetBuf_5cd6e7, (uint32_t *fp)) {
    void *buf;
    GAME_VAR(uint32_t, 0xa53b50) = GAME_VAR(uint32_t, 0xa53b50) + 1;
    buf = (void *)CALL_CDECL(0x5c5b32, 0x1000);
    fp[2] = (uint32_t)buf;
    if (buf == NULL) {
        fp[3] |= 4;
        fp[2] = (uint32_t)(fp + 5);
        fp[6] = 2;
    } else {
        fp[3] |= 8;
        fp[6] = 0x1000;
    }
    fp[1] = 0;
    fp[0] = fp[2];
}
