#include "../types/crt_file.h"

/* the C library: frees a file's buffer */
GAME_FN(0x5cb01f, CDECLCALL, void, Crt_FreeBuffer, (CrtFile *file)) {
    if ((file->flags & 0x83) == 0 || (file->flags & 8) == 0) return;
    CALL(Crt_Free, file->base);
    *(uint16_t *)&file->flags &= 0xfbf7;
    file->next = 0;
    file->base = 0;
    file->count = 0;
}
