#include "../decomp.h"

/* CRT _getbuf: give a FILE a 4096-byte buffer, or fall back to its 2-byte internal one */
GAME_FN(0x5cd6e7, CDECLCALL, void, CRT_GetBuf, (uint32_t *fp)) {
    GAME_VAR(uint32_t, 0xa53b50) += 1;
    void *buf = (void *)CALL(Crt_Malloc, 0x1000);
    fp[2] = (uint32_t)buf;
    if (buf) {
        fp[3] |= 8;
        fp[6] = 0x1000;
    } else {
        fp[3] |= 4;
        fp[2] = (uint32_t)(fp + 5);
        fp[6] = 2;
    }
    fp[1] = 0;
    fp[0] = fp[2];
}
