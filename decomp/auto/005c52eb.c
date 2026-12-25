#include "../decomp.h"

/* the C library's fclose, once the file is locked */

typedef struct CrtFileFields {
    uint8_t pad[0xc];
    uint32_t flags;     /* 0x0c, the status bits live in the low byte */
    uint32_t fd;        /* 0x10 */
    uint8_t pad2[8];
    uint32_t tmpname;   /* 0x1c, a block to give back to Crt_Free */
} CrtFileFields;

GAME_FN(0x5c52eb, CDECLCALL, int, Crt_FCloseLocked, (CrtFileFields *file)) {
    int result = -1;
    if (file->flags & 0x83) {
        result = CALL(Crt_Flush, file);
        CALL(Crt_FreeBuffer, file);
        if ((int)CALL(CRT_Close, file->fd) < 0) {
            result = -1;
        } else if (file->tmpname) {
            CALL(Crt_Free, file->tmpname);
            file->tmpname = 0;
        }
    }
    file->flags = 0;
    return result;
}
